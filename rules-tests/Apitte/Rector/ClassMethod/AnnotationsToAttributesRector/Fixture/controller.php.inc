<?php declare(strict_types = 1);

namespace Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector\Fixture;

use Apitte\Core\Annotation\Controller\Id;
use Apitte\Core\Annotation\Controller\Method;
use Apitte\Core\Annotation\Controller\Negotiation;
use Apitte\Core\Annotation\Controller\Negotiations;
use Apitte\Core\Annotation\Controller\OpenApi;
use Apitte\Core\Annotation\Controller\Path;
use Apitte\Core\Annotation\Controller\RequestBody;
use Apitte\Core\Annotation\Controller\RequestParameter;
use Apitte\Core\Annotation\Controller\RequestParameters;
use Apitte\Core\Annotation\Controller\Response;
use Apitte\Core\Annotation\Controller\Responses;
use Apitte\Core\Annotation\Controller\Tag;
use Apitte\Core\Schema\EndpointParameter;
use Apitte\Core\UI\Controller\IController;

/**
 * @Id("users")
 * @Path("/users")
 * @Tag("Users", value="User management")
 * @Tag("nice")
 * @OpenApi("
 *     tags:
 *         - name: Users
 *           description: 'User management'
 * ")
 */
final class Users implements IController
{

	/**
	 * Returns the user.
	 *
	 * @OpenApi("
	 *     summary: Get user
	 *     description: It's a user
	 * ")
	 * @Id("detail")
	 * @Path("/{id}")
	 * @Method("GET")
	 * @Tag("detail")
	 * @RequestParameters({
	 *     @RequestParameter(name="id", type="int", description="User ID"),
	 *     @RequestParameter(name="limit", type="int", in="query", required=false, allowEmpty=true, deprecated=true, description="Limit (max. 100), e.g. {10}"),
	 *     @RequestParameter(name="sort", type="string", in=EndpointParameter::IN_QUERY, required=false, enum={"asc", "desc"}),
	 *     @RequestParameter(name="size", type="int", in="query", required=false, enum={10, 20})
	 * })
	 * @Responses({
	 *     @Response(code="200", description="Success", entity="App\User"),
	 *     @Response(code="404", description="It's not found, see ""docs"""),
	 *     @Response(code="4XX", description="Other error"),
	 *     @Response("Default", entity=EndpointParameter::class),
	 * })
	 * @param int $id Identifier
	 * @return mixed[] User data
	 */
	public function detail(int $id): array
	{
		return [];
	}

	/**
	 * @Path("/")
	 * @Method({"POST", "PUT"})
	 * @RequestBody(entity="App\User", description="New user", required=true, validation=false)
	 * @Responses(@Response(code="201", description="Created"))
	 * @Negotiations({
	 *     @Negotiation("json", default=true),
	 *     @Negotiation(suffix="csv", renderer="App\Renderer")
	 * })
	 */
	public function create(): void
	{
	}

	/**
	 * @Path("/single")
	 * @Method("GET")
	 * @Negotiations(@Negotiation(suffix="json"))
	 * @RequestParameters(@RequestParameter(name="q", type="string", in="query"))
	 * @Responses(responses={@Response(code="200", description="Named")})
	 */
	public function single(): void
	{
	}

	/**
	 * @RequestParameters({
	 *     @RequestParameter(name="userId", type="int", description="User ID", in="path")
	 * })
	 */
	#[Path('/mixed/{userId}')]
	#[Method('GET')]
	public function mixed(): void
	{
	}

	/** Helper without annotations */
	public function helper(): void
	{
	}

}
-----
<?php declare(strict_types = 1);

namespace Tests\Rules\Apitte\Rector\ClassMethod\AnnotationsToAttributesRector\Fixture;

use Apitte\Core\Annotation\Controller\Id;
use Apitte\Core\Annotation\Controller\Method;
use Apitte\Core\Annotation\Controller\Negotiation;
use Apitte\Core\Annotation\Controller\Negotiations;
use Apitte\Core\Annotation\Controller\OpenApi;
use Apitte\Core\Annotation\Controller\Path;
use Apitte\Core\Annotation\Controller\RequestBody;
use Apitte\Core\Annotation\Controller\RequestParameter;
use Apitte\Core\Annotation\Controller\RequestParameters;
use Apitte\Core\Annotation\Controller\Response;
use Apitte\Core\Annotation\Controller\Responses;
use Apitte\Core\Annotation\Controller\Tag;
use Apitte\Core\Schema\EndpointParameter;
use Apitte\Core\UI\Controller\IController;

#[Id('users')]
#[Path('/users')]
#[Tag('Users', value: 'User management')]
#[Tag('nice')]
#[OpenApi('
     tags:
         - name: Users
           description: \'User management\'
 ')]
final class Users implements IController
{

	/**
	 * Returns the user.
	 *
	 * @param int $id Identifier
	 * @return mixed[] User data
	 */
	#[OpenApi('
     summary: Get user
     description: It\'s a user
 ')]
	#[Id('detail')]
	#[Path('/{id}')]
	#[Method('GET')]
	#[Tag('detail')]
	#[RequestParameter(name: 'id', type: 'int', description: 'User ID')]
	#[RequestParameter(name: 'limit', type: 'int', in: 'query', required: false, allowEmpty: true, deprecated: true, description: 'Limit (max. 100), e.g. {10}')]
	#[RequestParameter(name: 'sort', type: 'string', in: EndpointParameter::IN_QUERY, required: false, enum: ['asc', 'desc'])]
	#[RequestParameter(name: 'size', type: 'int', in: 'query', required: false, enum: [10, 20])]
	#[Response(code: '200', description: 'Success', entity: 'App\User')]
	#[Response(code: '404', description: "It's not found, see \"docs\"")]
	#[Response(code: '4XX', description: 'Other error')]
	#[Response('Default', entity: EndpointParameter::class)]
	public function detail(int $id): array
	{
		return [];
	}

	#[Path('/')]
	#[Method(['POST', 'PUT'])]
	#[RequestBody(entity: 'App\User', description: 'New user', required: true, validation: false)]
	#[Response(code: '201', description: 'Created')]
	#[Negotiation('json', default: true)]
	#[Negotiation(suffix: 'csv', renderer: 'App\Renderer')]
	public function create(): void
	{
	}

	#[Path('/single')]
	#[Method('GET')]
	#[Negotiation(suffix: 'json')]
	#[RequestParameter(name: 'q', type: 'string', in: 'query')]
	#[Response(code: '200', description: 'Named')]
	public function single(): void
	{
	}

	#[Path('/mixed/{userId}')]
	#[Method('GET')]
	#[RequestParameter(name: 'userId', type: 'int', description: 'User ID', in: 'path')]
	public function mixed(): void
	{
	}

	/** Helper without annotations */
	public function helper(): void
	{
	}

}
