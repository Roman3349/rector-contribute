<?php declare(strict_types = 1);

namespace Tests\Rules\Sentry\Rector\ClassMethod\HubToSentrySdkRector\Fixture;

use Sentry\ClientInterface;
use Tests\Rules\Sentry\Rector\ClassMethod\HubToSentrySdkRector\Source\Hub;
use Throwable;

final class OtherClasses
{

	public function capture(Hub $hub, ClientInterface $client, Throwable $e): void
	{
		$hub->captureException($e);
		$client->captureException($e);
	}

	public function setup(Hub $hub): void
	{
		$hub->configureScope(static fn (): null => null);
	}

}
