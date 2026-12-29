<?php declare(strict_types = 1);

use Contributte\Rector\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector;
use Rector\Config\RectorConfig;

return RectorConfig::configure()
	->withIndent("\t", 1)
	->withRules([AnnotationsToAttributesRector::class]);
