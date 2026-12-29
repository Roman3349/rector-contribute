<?php declare(strict_types = 1);

namespace Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector;

use Iterator;
use PHPUnit\Framework\Attributes\DataProvider;
use Rector\Testing\PHPUnit\AbstractRectorTestCase;

final class AnnotationsToAttributesRectorTest extends AbstractRectorTestCase
{

	/**
	 * @return Iterator<int, array{string}>
	 */
	public static function provideData(): Iterator
	{
		return self::yieldFilesFromDirectory(__DIR__ . '/Fixture');
	}

	#[DataProvider('provideData')]
	public function test(string $filePath): void
	{
		$this->doTestFile($filePath);
	}

	public function provideConfigFilePath(): string
	{
		return __DIR__ . '/config/configured_rule.php';
	}

}
