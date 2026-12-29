<?php declare(strict_types = 1);

namespace Tests\Rules\Sentry\Rector\ClassMethod\IntegrationSetupClientRector;

use Iterator;
use PHPUnit\Framework\Attributes\DataProvider;
use Rector\Testing\PHPUnit\AbstractRectorTestCase;

final class IntegrationSetupClientRectorTest extends AbstractRectorTestCase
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
