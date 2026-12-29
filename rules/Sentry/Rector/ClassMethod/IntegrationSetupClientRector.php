<?php declare(strict_types = 1);

namespace Contributte\Rector\Sentry\Rector\ClassMethod;

use PhpParser\Comment\Doc;
use PhpParser\Node;
use PhpParser\Node\Expr\Variable;
use PhpParser\Node\Name\FullyQualified;
use PhpParser\Node\Stmt\ClassMethod;
use PhpParser\NodeFinder;
use Rector\Rector\AbstractRector;

/**
 * Changes HubInterface $hub to ClientInterface $client in children of Contributte\Sentry\Integration\BaseIntegration
 */
final class IntegrationSetupClientRector extends AbstractRector
{

	private const SIGNATURE = ['Sentry\State\HubInterface', 'Sentry\Event', 'Sentry\EventHint'];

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
		return [ClassMethod::class];
	}

	public function refactor(Node $node): ?Node
	{
		assert($node instanceof ClassMethod);

		// Signature is specific enough, so the parent class (which may be indirect) is not checked
		if (!$this->isName($node, 'setup') || count($node->params) !== count(self::SIGNATURE)) {
			return null;
		}

		foreach (self::SIGNATURE as $key => $class) {
			$type = $node->params[$key]->type;

			if ($type === null || !$this->isName($type, $class)) {
				return null;
			}
		}

		$param = $node->params[0];
		$param->type = new FullyQualified('Sentry\ClientInterface');
		$variable = $param->var instanceof Variable ? $this->getName($param->var) : null;

		// The parameter keeps its name if it would collide with another variable or if it is still used
		if ($variable === null || $this->isUsed($node, 'client') || $this->isUsed($node, $variable)) {
			return $node;
		}

		$param->var = new Variable('client');
		$docComment = $node->getDocComment();

		if ($docComment !== null) {
			$text = preg_replace('~(@param\s+)\S*HubInterface(\s+)\$' . $variable . '\b~', '$1\Sentry\ClientInterface$2$client', $docComment->getText());
			$node->setDocComment(new Doc($text ?? $docComment->getText()));
		}

		return $node;
	}

	private function isUsed(ClassMethod $node, string $variable): bool
	{
		return $this->nodeFinder->findFirst(
			$node->stmts ?? [],
			static fn (Node $child): bool => $child instanceof Variable && $child->name === $variable,
		) !== null;
	}

}
