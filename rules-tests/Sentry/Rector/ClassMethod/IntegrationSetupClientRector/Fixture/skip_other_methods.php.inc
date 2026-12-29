<?php declare(strict_types = 1);

namespace Tests\Rules\Sentry\Rector\ClassMethod\IntegrationSetupClientRector\Fixture;

use Sentry\ClientInterface;
use Sentry\Event;
use Sentry\EventHint;
use Sentry\State\HubInterface;

final class OtherMethods
{

	public function process(HubInterface $hub, Event $event, EventHint $hint): void
	{
	}

	public function setup(HubInterface $hub): void
	{
	}

}

final class AlreadyUpgraded
{

	public function setup(ClientInterface $client, Event $event, EventHint $hint): ?Event
	{
		return $event;
	}

}
