<?php declare(strict_types = 1);

namespace Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector\Fixture;

use Apitte\Core\Annotation\Controller as Apitte;
use Apitte\Core\Annotation\Controller\Response as ApiDoc;
use Apitte\Core\Http\ApiResponse as Response;

/**
 * @Apitte\Path("/aliased")
 */
final class Aliased implements \Apitte\Core\UI\Controller\IController
{

	/**
	 * @Apitte\Path("/{id}")
	 * @Apitte\Method("GET")
	 * @Apitte\RequestParameters({
	 *     @Apitte\RequestParameter(name="id", type="int")
	 * })
	 * @Apitte\Responses({
	 *     @Apitte\Response(code="200", description="Success"),
	 *     @ApiDoc(code="500", description="Aliased class")
	 * })
	 */
	public function detail(Response $response): Response
	{
		return $response;
	}

	/**
	 * @\Apitte\Core\Annotation\Controller\Path("/fqn")
	 * @\Apitte\Core\Annotation\Controller\Method("DELETE")
	 * @\Apitte\Core\Annotation\Controller\Responses({
	 *     @\Apitte\Core\Annotation\Controller\Response(code="204", description="Deleted")
	 * })
	 */
	public function fqn(): void
	{
	}

}
-----
<?php declare(strict_types = 1);

namespace Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector\Fixture;

use Apitte\Core\Annotation\Controller as Apitte;
use Apitte\Core\Annotation\Controller\Response as ApiDoc;
use Apitte\Core\Http\ApiResponse as Response;

#[Apitte\Path('/aliased')]
final class Aliased implements \Apitte\Core\UI\Controller\IController
{

	#[Apitte\Path('/{id}')]
	#[Apitte\Method('GET')]
	#[Apitte\RequestParameter(name: 'id', type: 'int')]
	#[Apitte\Response(code: '200', description: 'Success')]
	#[ApiDoc(code: '500', description: 'Aliased class')]
	public function detail(Response $response): Response
	{
		return $response;
	}

	#[\Apitte\Core\Annotation\Controller\Path('/fqn')]
	#[\Apitte\Core\Annotation\Controller\Method('DELETE')]
	#[\Apitte\Core\Annotation\Controller\Response(code: '204', description: 'Deleted')]
	public function fqn(): void
	{
	}

}
