<?php declare(strict_types = 1);

namespace Tests\Set\Apitte014;

use Iterator;
use PHPUnit\Framework\Attributes\DataProvider;
use Rector\Testing\PHPUnit\AbstractRectorTestCase;

final class Apitte014Test extends AbstractRectorTestCase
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
		return __DIR__ . '/config/set.php';
	}

}
