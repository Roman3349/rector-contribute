# rector-contribute

[![Tests](https://github.com/Roman3349/rector-contribute/actions/workflows/tests.yml/badge.svg)](https://github.com/Roman3349/rector-contribute/actions/workflows/tests.yml)

[Rector](https://getrector.com) rules for upgrading [Contributte](https://contributte.org) packages.

## Installation

The package is not published on Packagist, add the repository to `composer.json` first.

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

```bash
make install
make tests
make qa
```
