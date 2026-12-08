
# AI engineering : introduction à la série

- **Créé le :** 30 novembre 2026
- **Dernière mise à jour :** 30 novembre 2026
- **Série :** AI engineering — 0/5
- **Rédaction :** avec l’aide de l’IA
- [Retour au README du dépôt](../../README.md)

Pourquoi un agent de développement réussit-il une tâche, puis échoue-t-il sur une tâche apparemment similaire ? La formulation de la demande compte, mais elle ne fait pas tout. L’agent dépend aussi des informations dont il dispose, des outils qu’il peut utiliser, des limites de son environnement et des vérifications effectuées sur son travail.

Cette série propose une grille de lecture pour comprendre et améliorer l’ensemble, sans attribuer chaque problème au modèle ou au prompt. Elle s’adresse aux personnes qui utilisent ou conçoivent des agents d’intelligence artificielle (IA), en particulier pour le développement logiciel.

## Trois questions complémentaires

Un **modèle de langage** produit des réponses à partir des informations qui lui sont fournies. Un **agent**, dans cette série, utilise un modèle et des outils pour accomplir une tâche, éventuellement en plusieurs étapes.

| Niveau | Question | Exemple de décision |
|---|---|---|
| **Prompt** : la demande et les consignes | Que veut-on obtenir ? | Décrire le bogue, les contraintes et les critères de réussite. |
| **Contexte** : les informations disponibles au moment utile | Que faut-il savoir pour agir ? | Fournir les fichiers pertinents, les conventions et les résultats des tests. |
| **Harness** : l’environnement qui encadre l’agent | Avec quels outils, permissions et contrôles travaille-t-il ? | Limiter les accès, exécuter des vérifications et prévoir une revue humaine. |

![Le prompt est inclus dans le contexte fourni au modèle ; le harness encadre l’agent avec des outils, des permissions et des vérifications.](../images/prompt-contexte-harness.svg)

Ce découpage est une aide à la réflexion, pas une frontière universelle. Le prompt fait partie du contexte ; le harness peut préparer ce contexte et inclure des instructions. La documentation d’[Anthropic sur l’ingénierie des prompts](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/overview) insiste sur les critères de réussite et leur évaluation. Son article sur l’[ingénierie du contexte](https://www.anthropic.com/research/effective-context-engineering-for-ai-agents) étend la question à l’ensemble des informations fournies au modèle. Birgitta Böckeler présente quant à elle le [harness des agents de code](https://martinfowler.com/articles/harness-engineering.html) comme un environnement de guides et de contrôles, dont le périmètre dépend du point de vue adopté.

## Une tâche, plusieurs causes possibles

Supposons qu’un agent modifie le mauvais composant en corrigeant un bogue. Il est tentant de réécrire immédiatement la demande. Pourtant, plusieurs explications sont possibles :

- la demande ne décrit pas assez précisément le comportement attendu ;
- un fichier ou une convention nécessaire manque au contexte ;
- l’agent ne dispose pas d’un outil de recherche adapté ;
- les tests ou la revue n’ont pas détecté la mauvaise modification ;
- le modèle ou le découpage de la tâche n’est pas adapté.

Ces pistes ne sont pas exclusives. Il faut examiner les faits et essayer les corrections sur des cas représentatifs, plutôt que supposer qu’une consigne plus longue réglera tout. Une réponse convaincante n’est pas une preuve de correction, et une vérification automatique ne couvre que ce qu’elle teste.

## Le parcours de la série

1. [**Prompt engineering**](prompt-engineering/prompt-engineering.md) : formuler une demande et des critères que l’on peut évaluer.
2. [**Context engineering**](context-engineering/context-engineering.md) : choisir et actualiser les informations utiles, notamment à l’aide d’outils de recherche ou d’un graphe de code.
3. [**Harness engineering**](harness-engineering/harness-engineering.md) : concevoir l’environnement, les permissions et les contrôles autour de l’agent.
4. [**Prompt, contexte, harness : trois niveaux complémentaires**](prompt-context-harness-engineering.md) : comparer les approches sur un même scénario.
5. [**Retours d’équipe pour les agents et compétences d’IA**](feedback-agents-ia-equipe.md) : transformer les observations individuelles en améliorations partagées et vérifiées.

Le dernier volet prolonge les précédents : une erreur ou une réussite observée peut conduire à revoir une instruction, un contexte ou un contrôle. Dans son article sur la [boucle de rétroaction collective](https://martinfowler.com/articles/reduce-friction-ai/feedback-flywheel.html), Rahul Garg décrit cette transformation des retours de session en ressources communes à l’équipe.

## Par où commencer ?

Choisir une tâche limitée et un résultat observable. Clarifier la demande, donner accès aux informations nécessaires, puis utiliser des outils et des permissions adaptés. Vérifier le résultat avec les tests et une revue proportionnée au risque ; noter ensuite ce qui pourrait être amélioré pour les prochaines tâches.

Il n’est pas nécessaire de construire immédiatement un système complexe. La série aide à identifier **quelle partie du système mérite d’être améliorée**, puis à vérifier si cette amélioration aide réellement.

## Sources

- Anthropic, [Prompt engineering overview](https://platform.claude.com/docs/en/build-with-claude/prompt-engineering/overview) : critères de réussite et évaluation des instructions.
- Anthropic, [Effective context engineering for AI agents](https://www.anthropic.com/research/effective-context-engineering-for-ai-agents) : sélection et gestion du contexte.
- Birgitta Böckeler, [Harness engineering for coding agent users](https://martinfowler.com/articles/harness-engineering.html), 2 avril 2026 : environnement, guides et contrôles des agents de code.
- Rahul Garg, [Feedback Flywheel](https://martinfowler.com/articles/reduce-friction-ai/feedback-flywheel.html), 8 avril 2026 : amélioration des ressources partagées à partir des retours.
- OpenAI, [OpenAI Academy](https://academy.openai.com/) : parcours de formation sur le prompting, les agents et le développement avec l’IA.
- OpenAI, [Prompt caching](https://developers.openai.com/api/docs/guides/prompt-caching) : réutilisation d’un préfixe de contexte, coûts et stratégie de mise en cache.
- DAIR.AI, [Prompt Engineering Guide](https://www.promptingguide.ai/) : techniques de prompt engineering, guides par modèle et références.
- Anthropic, [Claude Academy](https://academy.claude.com/) : formations gratuites sur Claude, les grands modèles de langage (LLM) et les équipes humain-agent.
- AWS, [Establish tiered human oversight and approval workflows](https://docs.aws.amazon.com/wellarchitected/latest/agentic-ai-lens/agentrel02-bp05.html) : classification des actions, contrôles automatisés et approbation humaine selon le risque.
- OpenAI, [Cookbook](https://developers.openai.com/cookbook) : recettes et exemples de mise en œuvre d’agents, d’API et d’intégrations.

Sources consultées le 30 novembre 2026. Les termes et les pratiques évoluent ; la série adopte des définitions pratiques plutôt qu’une classification normative.

## Historique des mises à jour

- 2026-11-30 — Création de l’article.
- 2026-11-30 — Ajout d’un schéma présentant le prompt, le contexte et le harness.
