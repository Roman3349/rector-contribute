<?php declare(strict_types = 1);

namespace Tests\Rules\Sentry\Rector\ClassMethod\HubToSentrySdkRector\Fixture;

use Sentry\Breadcrumb;
use Sentry\ClientInterface;
use Sentry\SentrySdk;
use Sentry\State\HubInterface;
use Sentry\State\Scope;
use Sentry\Tracing\TransactionContext;
use Throwable;

final class HubUsage
{

	public function __construct(
		private readonly HubInterface $hub,
	)
	{
	}

	public function capture(Throwable $e): void
	{
		$hub = SentrySdk::getCurrentHub();
		$hub->configureScope(static function (Scope $scope): void {
			$scope->setTag('feature', 'checkout');
		});
		$hub->captureException($e);
		SentrySdk::getCurrentHub()->captureMessage('Failed');
		$this->hub->addBreadcrumb(new Breadcrumb(Breadcrumb::LEVEL_INFO, Breadcrumb::TYPE_DEFAULT, 'checkout'));
		$this->hub->withScope(fn (Scope $scope) => $this->hub->captureLastError());
	}

	public function trace(ClientInterface $client): void
	{
		SentrySdk::init()->bindClient($client);
		$hub = SentrySdk::getCurrentHub();
		$hub->bindClient($client);
		$transaction = $hub->startTransaction(new TransactionContext('checkout'));
		$hub->setSpan($transaction);
		$hub->getSpan()?->finish();
		$hub->getTransaction()?->finish();
		$hub->pushScope();
		$hub->popScope();
		$hub->getLastEventId();
	}

	public function passedHub(Throwable $e): HubInterface
	{
		$hub = SentrySdk::getCurrentHub();
		$hub->captureException($e);

		return $hub;
	}

	public function parameter(?HubInterface $hub, Throwable $e): void
	{
		$hub?->captureException($e);
	}

	public function closure(Throwable $e): callable
	{
		$hub = SentrySdk::getCurrentHub();

		return static function () use ($hub, $e): void {
			$hub->captureException($e);
		};
	}

}
-----
<?php declare(strict_types = 1);

namespace Tests\Rules\Sentry\Rector\ClassMethod\HubToSentrySdkRector\Fixture;

use Sentry\Breadcrumb;
use Sentry\ClientInterface;
use Sentry\SentrySdk;
use Sentry\State\HubInterface;
use Sentry\State\Scope;
use Sentry\Tracing\TransactionContext;
use Throwable;

final class HubUsage
{

	public function __construct(
		private readonly HubInterface $hub,
	)
	{
	}

	public function capture(Throwable $e): void
	{
		\Sentry\configureIsolationScope(static function (Scope $scope): void {
			$scope->setTag('feature', 'checkout');
		});
		\Sentry\captureException($e);
		\Sentry\captureMessage('Failed');
		\Sentry\addBreadcrumb(new Breadcrumb(Breadcrumb::LEVEL_INFO, Breadcrumb::TYPE_DEFAULT, 'checkout'));
		\Sentry\withIsolationScope(fn (Scope $scope) => \Sentry\captureLastError());
	}

	public function trace(ClientInterface $client): void
	{
		\Sentry\SentrySdk::init($client);
		\Sentry\SentrySdk::getGlobalScope()->setClient($client);
		$transaction = \Sentry\startTransaction(new TransactionContext('checkout'));
		\Sentry\SentrySdk::getIsolationScope()->setSpan($transaction);
		\Sentry\SentrySdk::getIsolationScope()->getSpan()?->finish();
		\Sentry\SentrySdk::getIsolationScope()->getTransaction()?->finish();
		\Sentry\SentrySdk::pushIsolationScope();
		\Sentry\SentrySdk::popIsolationScope();
		\Sentry\SentrySdk::getLastEventId();
	}

	public function passedHub(Throwable $e): HubInterface
	{
		$hub = SentrySdk::getCurrentHub();
		\Sentry\captureException($e);

		return $hub;
	}

	public function parameter(?HubInterface $hub, Throwable $e): void
	{
		\Sentry\captureException($e);
	}

	public function closure(Throwable $e): callable
	{
		$hub = SentrySdk::getCurrentHub();

		return static function () use ($hub, $e): void {
			\Sentry\captureException($e);
		};
	}

}
