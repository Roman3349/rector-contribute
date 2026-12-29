<?php declare(strict_types = 1);

use Contributte\Rector\Set\ContributteSetList;
use Rector\Config\RectorConfig;

return RectorConfig::configure()
	->withIndent("\t", 1)
	->withSets([ContributteSetList::APITTE_014]);
