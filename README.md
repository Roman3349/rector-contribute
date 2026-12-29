![](https://heatbadger.now.sh/github/readme/Roman3349/rector-contribute/)

<p align=center>
  <a href="https://github.com/Roman3349/rector-contribute/actions"><img src="https://badgen.net/github/checks/Roman3349/rector-contribute/master"></a>
  <a href="https://github.com/Roman3349/rector-contribute/blob/master/composer.json"><img src="https://badgen.net/badge/php/%3E=8.2/blue"></a>
  <a href="https://github.com/Roman3349/rector-contribute/blob/master/LICENSE"><img src="https://badgen.net/github/license/Roman3349/rector-contribute"></a>
</p>
<p align=center>
  <a href="https://bit.ly/ctteg"><img src="https://badgen.net/badge/support/gitter/cyan"></a>
  <a href="https://bit.ly/cttfo"><img src="https://badgen.net/badge/support/forum/yellow"></a>
  <a href="https://contributte.org/partners.html"><img src="https://badgen.net/badge/sponsor/donations/F96854"></a>
</p>

<p align=center>
Website 🚀 <a href="https://contributte.org">contributte.org</a> | Contact 👨🏻‍💻 <a href="https://f3l1x.io">f3l1x.io</a> | Twitter 🐦 <a href="https://twitter.com/contributte">@contributte</a>
</p>

[Rector](https://getrector.com) rules for upgrading [Contributte](https://contributte.org) packages.

## Versions

| State | Version      | Branch   | Rector | PHP     |
|-------|--------------|----------|--------|---------|
| dev   | `dev-master` | `master` | 2.9.3+ | `>=8.2` |

## Installation

To install the latest version of `roman3349/rector-contribute` use [Composer](https://getcomposer.org). The package is not published on Packagist yet, so add its repository first.

```bash
composer config repositories.rector-contribute vcs https://github.com/Roman3349/rector-contribute
composer require --dev roman3349/rector-contribute:dev-master
```

## Usage

Commit your changes and run Rector **before** you update the upgraded package, some rules need the old classes to recognize types.

```php
<?php declare(strict_types = 1);

use Contributte\Rector\Set\ContributteSetList;
use Rector\Config\RectorConfig;

return RectorConfig::configure()
	->withPaths([__DIR__ . '/app'])
	->withIndent("\t", 1)
	->withImportNames(removeUnusedImports: true)
	->withSets([
		ContributteSetList::APITTE_014,
		ContributteSetList::SENTRY_06,
	]);
```

```bash
vendor/bin/rector process --dry-run
vendor/bin/rector process
```

`withImportNames()` is optional. It imports the new classes and removes imports of the removed ones.

## Sets

| Set           | Upgrade                                                           |
|---------------|-------------------------------------------------------------------|
| `APITTE_014`  | `contributte/apitte` 0.13 → 0.14                                  |
| `SENTRY_06`   | `contributte/sentry` 0.5 → 0.6, including `sentry/sentry` 4 → 5   |

### Apitte 0.14

Apitte 0.14 reads only attributes. Endpoints with annotations are **silently ignored**, so check the list of endpoints after the upgrade.

```diff
-	/**
-	 * @Path("/{id}")
-	 * @Method("GET")
-	 * @RequestParameters({
-	 *     @RequestParameter(name="id", type="int", description="User ID")
-	 * })
-	 * @Responses({
-	 *     @Response(code="200", description="Success"),
-	 *     @Response(code="404", description="Not found")
-	 * })
-	 */
+	#[Path('/{id}')]
+	#[Method('GET')]
+	#[RequestParameter(name: 'id', type: 'int', description: 'User ID')]
+	#[Response(code: '200', description: 'Success')]
+	#[Response(code: '404', description: 'Not found')]
 	public function detail(ApiRequest $request): array
```

- All annotations of controllers are converted to attributes. Annotations nested in `@Negotiations`, `@RequestParameters` and `@Responses` become repeated attributes, because the containers have been removed.
- Renamed classes: `ArraySerializator`, `ISerializator` and `DoctrineAnnotationLoader`.

What is left to you:

- Class names in NEON files.
- Methods of `DoctrineAnnotationLoader` overridden in your loader, e.g. `parseControllerClassAnnotations()` is now `parseControllerClassAttributes()`.

### Sentry 0.6

```diff
-	public function setup(HubInterface $hub, Event $event, EventHint $hint): ?Event
+	public function setup(ClientInterface $client, Event $event, EventHint $hint): ?Event
```

```diff
-	SentrySdk::getCurrentHub()->configureScope(static function (Scope $scope): void {
+	\Sentry\configureIsolationScope(static function (IsolationScope $scope): void {
```

- `BaseIntegration::setup()` receives the client instead of the hub.
- Calls of the removed Hub API are replaced by functions and `SentrySdk` methods.
- Renamed functions, methods and classes of the SDK (`withScope()`, `traceMetrics()`, `Scope`, `TraceMetrics`…).

What is left to you:

- Options of the SDK. `send_default_pii` was replaced by `data_collection`, which **collects more data by default**. Read the upgrade guides of [contributte/sentry](https://github.com/contributte/sentry/blob/master/UPGRADE.md) and the [SDK](https://github.com/getsentry/sentry-php/blob/master/UPGRADE-5.0.md).
- Hubs passed to other methods, stored in properties or returned. Run PHPStan after the upgrade to find them.

## Development

See [how to contribute](https://contributte.org/contributing.html) to this package.

This package is currently maintained by:

<a href="https://github.com/Roman3349">
  <img width="80" height="80" src="https://avatars.githubusercontent.com/Roman3349?s=80">
</a>

-----

Consider to [support](https://contributte.org/partners.html) **contributte** development team.
Also thank you for using this package.
