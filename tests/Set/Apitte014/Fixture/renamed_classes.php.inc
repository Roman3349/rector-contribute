<?php declare(strict_types = 1);

namespace Tests\Set\Apitte014\Fixture;

use Apitte\Core\DI\Loader\DoctrineAnnotationLoader;
use Apitte\Core\Schema\Serialization\ArraySerializator;
use Apitte\Core\Schema\Serialization\ISerializator;

final class Loader extends DoctrineAnnotationLoader
{

	public function createSerializer(): ISerializator
	{
		return new ArraySerializator();
	}

}
-----
<?php declare(strict_types = 1);

namespace Tests\Set\Apitte014\Fixture;

use Apitte\Core\DI\Loader\DoctrineAnnotationLoader;
use Apitte\Core\Schema\Serialization\ArraySerializator;
use Apitte\Core\Schema\Serialization\ISerializator;

final class Loader extends \Apitte\Core\DI\Loader\AttributeLoader
{

	public function createSerializer(): \Apitte\Core\Schema\Serialization\ISerializer
	{
		return new \Apitte\Core\Schema\Serialization\ArraySerializer();
	}

}
