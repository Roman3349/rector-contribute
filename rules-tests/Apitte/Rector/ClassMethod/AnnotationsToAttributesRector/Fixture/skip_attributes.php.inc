<?php declare(strict_types = 1);

namespace Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector\Fixture;

use Apitte\Core\Annotation\Controller\Path;
use Apitte\Core\Annotation\Controller\Response;

#[Path('/attributes')]
final class Attributes
{

	/**
	 * Mentions @Path("/x") only in the text
	 */
	#[Path('/')]
	#[Response(code: '200', description: 'Success')]
	public function detail(): void
	{
	}

}
