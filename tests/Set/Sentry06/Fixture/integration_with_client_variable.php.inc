<?php declare(strict_types = 1);

namespace Tests\Set\Sentry06\Fixture;

use Contributte\Sentry\Integration\BaseIntegration;
use Sentry\Event;
use Sentry\EventHint;
use Sentry\State\HubInterface;

final class IntegrationWithClientVariable extends BaseIntegration
{

	public function setup(HubInterface $hub, Event $event, EventHint $hint): ?Event
	{
		$client = $hub->getClient();

		return $client === null ? null : $event;
	}

}
-----
<?php declare(strict_types = 1);

namespace Tests\Set\Sentry06\Fixture;

use Contributte\Sentry\Integration\BaseIntegration;
use Sentry\Event;
use Sentry\EventHint;
use Sentry\State\HubInterface;

final class IntegrationWithClientVariable extends BaseIntegration
{

	public function setup(\Sentry\ClientInterface $hub, Event $event, EventHint $hint): ?Event
	{
		$client = \Sentry\SentrySdk::getClient();

		return $client === null ? null : $event;
	}

}
