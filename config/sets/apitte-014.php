<?php declare(strict_types = 1);

use Contributte\Rector\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector;
use Rector\Config\RectorConfig;
use Rector\Renaming\Rector\Name\RenameClassRector;

return static function (RectorConfig $rectorConfig): void {
	$rectorConfig->rule(AnnotationsToAttributesRector::class);
	$rectorConfig->ruleWithConfiguration(RenameClassRector::class, [
		'Apitte\Core\DI\Loader\DoctrineAnnotationLoader' => 'Apitte\Core\DI\Loader\AttributeLoader',
		'Apitte\Core\Schema\Serialization\ArraySerializator' => 'Apitte\Core\Schema\Serialization\ArraySerializer',
		'Apitte\Core\Schema\Serialization\ISerializator' => 'Apitte\Core\Schema\Serialization\ISerializer',
	]);
};
