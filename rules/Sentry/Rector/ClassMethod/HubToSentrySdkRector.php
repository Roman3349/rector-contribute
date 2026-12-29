<?php declare(strict_types = 1);

namespace Contributte\Rector\Sentry\Rector\ClassMethod;

use PhpParser\Node;
use PhpParser\Node\Expr;
use PhpParser\Node\Expr\Assign;
use PhpParser\Node\Expr\Closure;
use PhpParser\Node\Expr\FuncCall;
use PhpParser\Node\Expr\MethodCall;
use PhpParser\Node\Expr\NullsafeMethodCall;
use PhpParser\Node\Expr\StaticCall;
use PhpParser\Node\Expr\Variable;
use PhpParser\Node\Name\FullyQualified;
use PhpParser\Node\NullableType;
use PhpParser\Node\Stmt\ClassMethod;
use PhpParser\Node\Stmt\Expression;
use PhpParser\Node\Stmt\Function_;
use PhpParser\NodeFinder;
use Rector\Rector\AbstractRector;

/**
 * Replaces Hub API removed in Sentry SDK 5
 */
final class HubToSentrySdkRector extends AbstractRector
{

	private const SDK = 'Sentry\SentrySdk';

	private const HUBS = ['Sentry\State\HubInterface', 'Sentry\State\Hub', 'Sentry\State\HubAdapter'];

	/**
	 * Replaced by functions in namespace Sentry
	 */
	private const FUNCTIONS = [
		'addBreadcrumb' => 'addBreadcrumb',
		'captureCheckIn' => 'captureCheckIn',
		'captureEvent' => 'captureEvent',
		'captureException' => 'captureException',
		'captureLastError' => 'captureLastError',
		'captureMessage' => 'captureMessage',
		'configureScope' => 'configureIsolationScope',
		'startTransaction' => 'startTransaction',
		'withScope' => 'withIsolationScope',
	];

	/**
	 * Replaced by static methods of SentrySdk
	 */
	private const STATIC_METHODS = [
		'getClient' => 'getClient',
		'getLastEventId' => 'getLastEventId',
		'popScope' => 'popIsolationScope',
		'pushScope' => 'pushIsolationScope',
	];

	/**
	 * Replaced by methods of objects returned by SentrySdk
	 */
	private const OBJECT_METHODS = [
		'bindClient' => ['getGlobalScope', 'setClient'],
		'getIntegration' => ['getClient', 'getIntegration'],
		'getSpan' => ['getIsolationScope', 'getSpan'],
		'getTransaction' => ['getIsolationScope', 'getTransaction'],
		'setSpan' => ['getIsolationScope', 'setSpan'],
	];

	public function __construct(
		private readonly NodeFinder $nodeFinder,
	)
	{
	}

	/**
	 * @return array<class-string<Node>>
	 */
	public function getNodeTypes(): array
	{
		return [ClassMethod::class, Function_::class, Closure::class, MethodCall::class, NullsafeMethodCall::class, StaticCall::class];
	}

	public function refactor(Node $node): ?Node
	{
		if ($node instanceof ClassMethod || $node instanceof Function_ || $node instanceof Closure) {
			return $this->refactorHubVariables($node);
		}

		if ($node instanceof StaticCall) {
			return $this->refactorGlobalEventProcessor($node);
		}

		assert($node instanceof MethodCall || $node instanceof NullsafeMethodCall);

		// SentrySdk::init()->bindClient($client)
		if ($node->var instanceof StaticCall && $this->isSdkCall($node->var, 'init') && $node->var->args === [] && $this->isName($node->name, 'bindClient')) {
			return $this->callSdk('init', $node->args);
		}

		return $this->isHub($node->var) ? $this->replaceHubCall($node) : null;
	}

	/**
	 * Replaces calls on hubs in parameters and variables. The type of the variable is not used,
	 * because it is not known after the upgrade to SDK 5 or after a change of the surrounding code.
	 */
	private function refactorHubVariables(ClassMethod|Function_|Closure $node): ?Node
	{
		$assigned = $this->findAssignedHubs($node);
		$variables = [...array_keys($assigned), ...$this->findHubParameters($node)];
		$changed = false;

		if ($variables === []) {
			return null;
		}

		$stmts = $node->stmts ?? [];
		$isHubCall = static fn (Node $child): bool => ($child instanceof MethodCall || $child instanceof NullsafeMethodCall)
			&& $child->var instanceof Variable
			&& in_array($child->var->name, $variables, true);

		foreach ($this->nodeFinder->find($stmts, $isHubCall) as $call) {
			assert($call instanceof MethodCall || $call instanceof NullsafeMethodCall);
			$changed = $changed || $this->replaceHubCall($call) !== null;
		}

		$this->traverseNodesWithCallable(
			$stmts,
			fn (Node $child): ?Node => ($child instanceof MethodCall || $child instanceof NullsafeMethodCall) && $isHubCall($child) ? $this->replaceHubCall($child) : null,
		);

		// Remove assignments of variables, which are not used anymore
		foreach ($assigned as $variable => $key) {
			$usages = $this->nodeFinder->find($stmts, static fn (Node $child): bool => $child instanceof Variable && $child->name === $variable);

			if (count($usages) === 1) {
				unset($node->stmts[$key]);
				$changed = true;
			}
		}

		return $changed ? $node : null;
	}

	/**
	 * @return array<string, int> Variable name => key of the statement $hub = SentrySdk::getCurrentHub()
	 */
	private function findAssignedHubs(ClassMethod|Function_|Closure $node): array
	{
		$variables = [];

		foreach ($node->stmts ?? [] as $key => $stmt) {
			if ($stmt instanceof Expression
				&& $stmt->expr instanceof Assign
				&& $stmt->expr->var instanceof Variable
				&& is_string($stmt->expr->var->name)
				&& $this->isSdkCall($stmt->expr->expr, 'getCurrentHub')
			) {
				$variables[$stmt->expr->var->name] = $key;
			}
		}

		return $variables;
	}

	/**
	 * @return list<string>
	 */
	private function findHubParameters(ClassMethod|Function_|Closure $node): array
	{
		$variables = [];

		foreach ($node->params as $param) {
			$type = $param->type instanceof NullableType ? $param->type->type : $param->type;

			if ($type !== null && $this->isNames($type, self::HUBS) && $param->var instanceof Variable && is_string($param->var->name)) {
				$variables[] = $param->var->name;
			}
		}

		return $variables;
	}

	private function replaceHubCall(MethodCall|NullsafeMethodCall $node): ?Expr
	{
		$name = $this->getName($node->name);

		if ($name === null || $node->isFirstClassCallable()) {
			return null;
		}

		$args = $node->args;

		if (isset(self::FUNCTIONS[$name])) {
			return new FuncCall(new FullyQualified('Sentry\\' . self::FUNCTIONS[$name]), $args);
		}

		if (isset(self::STATIC_METHODS[$name])) {
			return $this->callSdk(self::STATIC_METHODS[$name], $args);
		}

		if (isset(self::OBJECT_METHODS[$name])) {
			[$getter, $method] = self::OBJECT_METHODS[$name];

			return new MethodCall($this->callSdk($getter), $method, $args);
		}

		return null;
	}

	private function refactorGlobalEventProcessor(StaticCall $node): ?Node
	{
		if (!$this->isName($node->name, 'addGlobalEventProcessor') || !$this->isNames($node->class, ['Sentry\State\Scope', 'Sentry\State\IsolationScope'])) {
			return null;
		}

		return new MethodCall($this->callSdk('getGlobalScope'), 'addEventProcessor', $node->args);
	}

	private function isHub(Expr $expr): bool
	{
		return $this->isSdkCall($expr, 'getCurrentHub')
			|| array_intersect($this->getType($expr)->getObjectClassNames(), self::HUBS) !== [];
	}

	private function isSdkCall(Expr $expr, string $method): bool
	{
		return $expr instanceof StaticCall && $this->isName($expr->class, self::SDK) && $this->isName($expr->name, $method);
	}

	/**
	 * @param array<Node\Arg|Node\ArgPlaceholder|Node\VariadicPlaceholder> $args
	 */
	private function callSdk(string $method, array $args = []): StaticCall
	{
		return new StaticCall(new FullyQualified(self::SDK), $method, $args);
	}

}
