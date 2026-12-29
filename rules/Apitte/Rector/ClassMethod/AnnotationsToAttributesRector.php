<?php declare(strict_types = 1);

namespace Contributte\Rector\Apitte\Rector\ClassMethod;

use PhpParser\Node;
use PhpParser\Node\AttributeGroup;
use PhpParser\Node\Scalar\Int_;
use PhpParser\Node\Scalar\String_;
use PhpParser\Node\Stmt\Class_;
use PhpParser\Node\Stmt\ClassMethod;
use PHPStan\PhpDocParser\Ast\PhpDoc\PhpDocTagNode;
use PHPStan\PhpDocParser\Ast\PhpDoc\PhpDocTextNode;
use Rector\BetterPhpDocParser\PhpDoc\ArrayItemNode;
use Rector\BetterPhpDocParser\PhpDoc\DoctrineAnnotationTagValueNode;
use Rector\BetterPhpDocParser\PhpDocInfo\PhpDocInfoFactory;
use Rector\BetterPhpDocParser\ValueObject\PhpDoc\DoctrineAnnotation\CurlyListNode;
use Rector\Comments\NodeDocBlock\DocBlockUpdater;
use Rector\Naming\Naming\UseImportsResolver;
use Rector\Php80\ValueObject\AnnotationToAttribute;
use Rector\PhpAttribute\NodeFactory\PhpAttributeGroupFactory;
use Rector\Rector\AbstractRector;

/**
 * Converts Apitte annotations to attributes, including annotations nested in containers
 */
final class AnnotationsToAttributesRector extends AbstractRector
{

	private const NAMESPACE = 'Apitte\Core\Annotation\Controller\\';

	private const ANNOTATIONS = ['Id', 'Method', 'OpenApi', 'Path', 'RequestBody', 'Tag'];

	/**
	 * Annotations removed in Apitte 0.14, their content becomes repeated attributes
	 */
	private const CONTAINERS = [
		'Negotiations' => 'Negotiation',
		'RequestParameters' => 'RequestParameter',
		'Responses' => 'Response',
	];

	public function __construct(
		private readonly PhpDocInfoFactory $phpDocInfoFactory,
		private readonly PhpAttributeGroupFactory $attributeGroupFactory,
		private readonly UseImportsResolver $useImportsResolver,
		private readonly DocBlockUpdater $docBlockUpdater,
	)
	{
	}

	/**
	 * @return array<class-string<Node>>
	 */
	public function getNodeTypes(): array
	{
		return [Class_::class, ClassMethod::class];
	}

	public function refactor(Node $node): ?Node
	{
		assert($node instanceof Class_ || $node instanceof ClassMethod);
		$phpDocNode = $this->phpDocInfoFactory->createFromNode($node)?->getPhpDocNode();
		$groups = [];

		if ($phpDocNode === null) {
			return null;
		}

		foreach ($phpDocNode->children as $key => $tag) {
			if (!$tag instanceof PhpDocTagNode || !$tag->value instanceof DoctrineAnnotationTagValueNode) {
				continue;
			}

			$converted = $this->convert($tag->value);

			if ($converted === []) {
				continue;
			}

			$groups = [...$groups, ...$converted];

			// Rector treats a text below the annotation as a part of the annotation, keep it
			$text = $this->findTextBelow((string) $tag->value->getOriginalContent());

			if ($text !== '') {
				$phpDocNode->children[$key] = new PhpDocTextNode($text);
			} else {
				unset($phpDocNode->children[$key]);
			}
		}

		if ($groups === []) {
			return null;
		}

		$this->docBlockUpdater->updateRefactoredNodeWithPhpDocInfo($node);
		$node->attrGroups = [...$node->attrGroups, ...$groups];

		return $node;
	}

	/**
	 * @return list<AttributeGroup>
	 */
	private function convert(DoctrineAnnotationTagValueNode $annotation): array
	{
		foreach (self::ANNOTATIONS as $name) {
			if ($annotation->hasClassName(self::NAMESPACE . $name)) {
				return [$this->createAttribute($annotation, $name)];
			}
		}

		foreach (self::CONTAINERS as $container => $name) {
			if ($annotation->hasClassName(self::NAMESPACE . $container)) {
				return array_map(
					fn (DoctrineAnnotationTagValueNode $nested): AttributeGroup => $this->createAttribute($nested, $name),
					$this->findNested($annotation->getValues()),
				);
			}
		}

		return [];
	}

	private function createAttribute(DoctrineAnnotationTagValueNode $annotation, string $name): AttributeGroup
	{
		$group = $this->attributeGroupFactory->create(
			$annotation,
			new AnnotationToAttribute(self::NAMESPACE . $name),
			$this->useImportsResolver->resolveBareUses(),
		);

		// Rector converts code="200" to an integer, but attributes accept only strings
		foreach ($group->attrs[0]->args as $arg) {
			if ($arg->value instanceof Int_) {
				$arg->value = new String_((string) $arg->value->value);
			}
		}

		return $group;
	}

	private function findTextBelow(string $content): string
	{
		// Arguments in (nested) parentheses, which may be also inside of strings, followed by the text
		$matched = preg_match('~^(\((?:[^()"]++|"(?:[^"]++|"")*+"|(?1))*+\))(.*)$~s', $content, $matches);

		return $matched === 1 ? trim($matches[2]) : '';
	}

	/**
	 * @param array<mixed> $values
	 * @return list<DoctrineAnnotationTagValueNode>
	 */
	private function findNested(array $values): array
	{
		$nested = [];

		foreach ($values as $value) {
			$value = $value instanceof ArrayItemNode ? $value->value : $value;

			if ($value instanceof DoctrineAnnotationTagValueNode) {
				$nested[] = $value;
			} elseif ($value instanceof CurlyListNode) {
				$nested = [...$nested, ...$this->findNested($value->getValues())];
			}
		}

		return $nested;
	}

}
