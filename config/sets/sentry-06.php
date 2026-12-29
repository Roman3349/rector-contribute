<?php declare(strict_types = 1);

use Contributte\Rector\Sentry\Rector\ClassMethod\HubToSentrySdkRector;
use Contributte\Rector\Sentry\Rector\ClassMethod\IntegrationSetupClientRector;
use Rector\Config\RectorConfig;
use Rector\Renaming\Rector\FuncCall\RenameFunctionRector;
use Rector\Renaming\Rector\MethodCall\RenameMethodRector;
use Rector\Renaming\Rector\Name\RenameClassRector;
use Rector\Renaming\ValueObject\MethodCallRename;

return static function (RectorConfig $rectorConfig): void {
	// Order matters, usages of $hub have to be replaced before the parameter is changed
	$rectorConfig->rule(HubToSentrySdkRector::class);
	$rectorConfig->rule(IntegrationSetupClientRector::class);
	$rectorConfig->ruleWithConfiguration(RenameFunctionRector::class, [
		'Sentry\configureScope' => 'Sentry\configureIsolationScope',
		'Sentry\getW3CTraceparent' => 'Sentry\getTraceparent',
		'Sentry\traceMetrics' => 'Sentry\metrics',
		'Sentry\trace_metrics' => 'Sentry\metrics',
		'Sentry\withScope' => 'Sentry\withIsolationScope',
	]);
	$rectorConfig->ruleWithConfiguration(RenameMethodRector::class, [
		new MethodCallRename('Sentry\Tracing\SpanStatus', 'resourceExchausted', 'resourceExhausted'),
		new MethodCallRename('Sentry\Tracing\PropagationContext', 'toW3CTraceparent', 'toTraceparent'),
		new MethodCallRename('Sentry\Tracing\Span', 'toW3CTraceparent', 'toTraceparent'),
	]);
	$rectorConfig->ruleWithConfiguration(RenameClassRector::class, [
		'Sentry\Metrics\TraceMetrics' => 'Sentry\Metrics\Metrics',
		'Sentry\State\Scope' => 'Sentry\State\IsolationScope',
	]);
};
