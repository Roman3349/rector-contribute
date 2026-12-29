<?php declare(strict_types = 1);

use Contributte\Rector\Sentry\Rector\ClassMethod\HubToSentrySdkRector;
use Rector\Config\RectorConfig;

return RectorConfig::configure()
	->withIndent("\t", 1)
	->withRules([HubToSentrySdkRector::class]);
