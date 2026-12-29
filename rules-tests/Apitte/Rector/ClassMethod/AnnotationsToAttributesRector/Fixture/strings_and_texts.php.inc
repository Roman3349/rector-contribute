<?php declare(strict_types = 1);

namespace Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector\Fixture;

use Apitte\Core\Annotation\Controller\{Id, Method, Negotiation, Negotiations, OpenApi, Path, RequestBody, RequestParameter, RequestParameters, Response, Responses, Tag};

/**
 * @Path("/old")
 * @Tag("version", value="1")
 * @Tag("2024")
 */
final class Strings implements \Apitte\Core\UI\Controller\IController
{

	/**
	 * Summary.
	 *
	 * @Path("/{id}")
	 * @Method("GET")
	 * @Id("1")
	 * @RequestParameters({
	 *     @RequestParameter(name="id", type="int", description="123"),
	 *     @RequestParameter(name="42", type="string", in="query", enum={"10", "20"}, description="Multi
	 *       line text"),
	 *     @RequestParameter(name="cb", type="string", in="query", description="Příliš žluťoučký {a}, (b), @Response and })")
	 * })
	 * @Responses({
	 *     @Response(code="200", description="200", entity="App\\User"),
	 *     @Response(code="201", description="App\User[]", entity="App\User[]"),
	 *
	 *     @Response(description="$var {$x} \n", code="default"),
	 * })
	 *
	 * Text after the annotations.
	 */
	public function a(): void
	{
	}

	/**
	 * @Path("/b")
	 * @Method("POST")
	 * @Responses({
	 *     @Response(code="200", description="ok")
	 * })
	 * Text directly below.
	 * @throws \RuntimeException When fails
	 */
	public function b(): void
	{
	}

	/** @Path("/c") @Method("GET") */
	public function c(): void
	{
	}

	/**
	 * @OpenApi("
	 *     summary: ""Quoted""
	 *     parameters:
	 *         - name: x
	 *           in: query
	 *     responses:
	 *         '200':
	 *             description: 'Text * with star'
	 * ")
	 * @Path("/d")
	 * @Method("GET")
	 * @RequestBody("Only description")
	 */
	public function d(): void
	{
	}

}
-----
<?php declare(strict_types = 1);

namespace Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector\Fixture;

use Apitte\Core\Annotation\Controller\{Id, Method, Negotiation, Negotiations, OpenApi, Path, RequestBody, RequestParameter, RequestParameters, Response, Responses, Tag};

#[Path('/old')]
#[Tag('version', value: '1')]
#[Tag('2024')]
final class Strings implements \Apitte\Core\UI\Controller\IController
{

	/**
	 * Summary.
	 *
	 * Text after the annotations.
	 */
	#[Path('/{id}')]
	#[Method('GET')]
	#[Id('1')]
	#[RequestParameter(name: 'id', type: 'int', description: '123')]
	#[RequestParameter(name: '42', type: 'string', in: 'query', enum: ['10', '20'], description: 'Multi
       line text')]
	#[RequestParameter(name: 'cb', type: 'string', in: 'query', description: 'Příliš žluťoučký {a}, (b), @Response and })')]
	#[Response(code: '200', description: '200', entity: 'App\\\\User')]
	#[Response(code: '201', description: 'App\User[]', entity: 'App\User[]')]
	#[Response(description: '$var {$x} \n', code: 'default')]
	public function a(): void
	{
	}

	/**
	 * Text directly below.
	 * @throws \RuntimeException When fails
	 */
	#[Path('/b')]
	#[Method('POST')]
	#[Response(code: '200', description: 'ok')]
	public function b(): void
	{
	}

	#[Path('/c')]
	#[Method('GET')]
	public function c(): void
	{
	}

	#[OpenApi('
     summary: "Quoted"
     parameters:
         - name: x
           in: query
     responses:
         \'200\':
             description: \'Text * with star\'
 ')]
	#[Path('/d')]
	#[Method('GET')]
	#[RequestBody('Only description')]
	public function d(): void
	{
	}

}
