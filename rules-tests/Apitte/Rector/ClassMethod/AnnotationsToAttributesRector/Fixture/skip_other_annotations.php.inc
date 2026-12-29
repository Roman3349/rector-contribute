<?php declare(strict_types = 1);

namespace Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector\Fixture;

use Symfony\Component\Routing\Annotation\Method;
use Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector\Source\Response;
use Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector\Source\Responses;

/**
 * @Tag("without import")
 */
final class OtherAnnotations
{

	/**
	 * @Method("GET")
	 * @Responses({
	 *     @Response(code="200", description="Success")
	 * })
	 */
	public function detail(): void
	{
	}

}
