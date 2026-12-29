<?php declare(strict_types = 1);

namespace Tests\Rules\Sentry\Rector\ClassMethod\IntegrationSetupClientRector\Fixture;

use Contributte\Sentry\Integration\BaseIntegration;
use Sentry\Event;
use Sentry\EventHint;
use Sentry\State\HubInterface;

final class UnusedHub extends BaseIntegration
{

	/**
	 * @param HubInterface $hub Current instance
	 * @param Event $event Sentry event
	 */
	public function setup(HubInterface $hub, Event $event, EventHint $hint): ?Event
	{
		$event->setTag('gateway', 'test');

		return $event;
	}

}
-----
<?php declare(strict_types = 1);

namespace Tests\Rules\Sentry\Rector\ClassMethod\IntegrationSetupClientRector\Fixture;

use Contributte\Sentry\Integration\BaseIntegration;
use Sentry\Event;
use Sentry\EventHint;
use Sentry\State\HubInterface;

final class UnusedHub extends BaseIntegration
{

	/**
	 * @param \Sentry\ClientInterface $client Current instance
	 * @param Event $event Sentry event
	 */
	public function setup(\Sentry\ClientInterface $client, Event $event, EventHint $hint): ?Event
	{
		$event->setTag('gateway', 'test');

		return $event;
	}

}
