<?php declare(strict_types = 1);

namespace Tests\Rules\Sentry\Rector\ClassMethod\HubToSentrySdkRector\Source;

use Throwable;

final class Hub
{

	public function captureException(Throwable $e): void
	{
		// Not a Sentry hub
	}

	public function configureScope(callable $callback): void
	{
		// Not a Sentry hub
	}

}
