<?php declare(strict_types = 1);

namespace Tests\Set\Sentry06\Fixture;

use Contributte\Sentry\Integration\BaseIntegration;
use Sentry\Event;
use Sentry\EventHint;
use Sentry\State\HubInterface;

final class Integration extends BaseIntegration
{

	/**
	 * Sets up the event
	 *
	 * @param HubInterface $hub Sentry hub
	 * @param Event $event Sentry event
	 */
	public function setup(HubInterface $hub, Event $event, EventHint $hint): ?Event
	{
		$options = $hub->getClient()?->getOptions();

		if ($options === null || $hub->getIntegration(self::class) === null) {
			return $event;
		}

		$event->setTag('release', (string) $options->getRelease());

		return $event;
	}

}
-----
<?php declare(strict_types = 1);

namespace Tests\Set\Sentry06\Fixture;

use Contributte\Sentry\Integration\BaseIntegration;
use Sentry\Event;
use Sentry\EventHint;
use Sentry\State\HubInterface;

final class Integration extends BaseIntegration
{

	/**
	 * Sets up the event
	 *
	 * @param \Sentry\ClientInterface $client Sentry hub
	 * @param Event $event Sentry event
	 */
	public function setup(\Sentry\ClientInterface $client, Event $event, EventHint $hint): ?Event
	{
		$options = \Sentry\SentrySdk::getClient()?->getOptions();

		if ($options === null || \Sentry\SentrySdk::getClient()->getIntegration(self::class) === null) {
			return $event;
		}

		$event->setTag('release', (string) $options->getRelease());

		return $event;
	}

}
