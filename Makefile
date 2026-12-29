.PHONY: install
install:
	composer update

.PHONY: qa
qa: phpstan cs

.PHONY: cs
cs:
ifdef GITHUB_ACTION
	vendor/bin/phpcs --standard=ruleset.xml --encoding=utf-8 --extensions="php" --colors -nsp -q --report=checkstyle config rules rules-tests src tests | cs2pr
else
	vendor/bin/phpcs --standard=ruleset.xml --encoding=utf-8 --extensions="php" --colors -nsp config rules rules-tests src tests
endif

.PHONY: csf
csf:
	vendor/bin/phpcbf --standard=ruleset.xml --encoding=utf-8 --extensions="php" --colors -nsp config rules rules-tests src tests

.PHONY: phpstan
phpstan:
	vendor/bin/phpstan analyse -c phpstan.neon

.PHONY: tests
tests:
	vendor/bin/phpunit

.PHONY: coverage
coverage:
ifdef GITHUB_ACTION
	vendor/bin/phpunit --coverage-clover coverage.xml
else
	vendor/bin/phpunit --coverage-html coverage
endif
