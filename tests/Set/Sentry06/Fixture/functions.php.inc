<?php declare(strict_types = 1);

namespace Tests\Set\Sentry06\Fixture;

use Sentry\Event;
use Sentry\State\Scope;
use Sentry\Tracing\Span;
use Sentry\Tracing\SpanStatus;
use function Sentry\withScope;

function functions(Span $span): string
{
	\Sentry\configureScope(static function (Scope $scope): void {
		$scope->setTag('feature', 'checkout');
	});
	withScope(static function (Scope $scope): void {
		$scope->setTag('feature', 'checkout');
	});
	Scope::addGlobalEventProcessor(static fn (Event $event): Event => $event);
	\Sentry\traceMetrics()->count('checkout.failed', 1);
	$span->setStatus(SpanStatus::resourceExchausted());

	return \Sentry\getW3CTraceparent() . $span->toW3CTraceparent();
}
-----
<?php declare(strict_types = 1);

namespace Tests\Set\Sentry06\Fixture;

use Sentry\Event;
use Sentry\State\Scope;
use Sentry\Tracing\Span;
use Sentry\Tracing\SpanStatus;
use function Sentry\withScope;

function functions(Span $span): string
{
	\Sentry\configureIsolationScope(static function (\Sentry\State\IsolationScope $scope): void {
		$scope->setTag('feature', 'checkout');
	});
	\Sentry\withIsolationScope(static function (\Sentry\State\IsolationScope $scope): void {
		$scope->setTag('feature', 'checkout');
	});
	\Sentry\SentrySdk::getGlobalScope()->addEventProcessor(static fn (Event $event): Event => $event);
	\Sentry\metrics()->count('checkout.failed', 1);
	$span->setStatus(SpanStatus::resourceExhausted());

	return \Sentry\getTraceparent() . $span->toTraceparent();
}
