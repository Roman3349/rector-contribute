<?php declare(strict_types = 1);

namespace Tests\Rules\Sentry\Rector\ClassMethod\IntegrationSetupClientRector\Fixture;

use Contributte\Sentry\Integration\BaseIntegration;
use Sentry\Event;
use Sentry\EventHint;
use Sentry\State\HubInterface;

final class UsedHub extends BaseIntegration
{

	public function setup(HubInterface $hub, Event $event, EventHint $hint): ?Event
	{
		return $this->process($hub, $event);
	}

}

final class UsedClient extends BaseIntegration
{

	public function setup(HubInterface $hub, Event $event, EventHint $hint): ?Event
	{
		$client = $this->createClient();

		return $client === null ? null : $event;
	}

}
-----
<?php declare(strict_types = 1);

namespace Tests\Rules\Sentry\Rector\ClassMethod\IntegrationSetupClientRector\Fixture;

use Contributte\Sentry\Integration\BaseIntegration;
use Sentry\Event;
use Sentry\EventHint;
use Sentry\State\HubInterface;

final class UsedHub extends BaseIntegration
{

	public function setup(\Sentry\ClientInterface $hub, Event $event, EventHint $hint): ?Event
	{
		return $this->process($hub, $event);
	}

}

final class UsedClient extends BaseIntegration
{

	public function setup(\Sentry\ClientInterface $hub, Event $event, EventHint $hint): ?Event
	{
		$client = $this->createClient();

		return $client === null ? null : $event;
	}

}
