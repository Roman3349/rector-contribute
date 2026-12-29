<?php declare(strict_types = 1);

namespace Contributte\Rector\Set;

final class ContributteSetList
{

	/**
	 * contributte/apitte 0.13 -> 0.14
	 */
	public const APITTE_014 = __DIR__ . '/../../config/sets/apitte-014.php';

	/**
	 * contributte/sentry 0.5 -> 0.6, including Sentry SDK 4 -> 5
	 */
	public const SENTRY_06 = __DIR__ . '/../../config/sets/sentry-06.php';

}
