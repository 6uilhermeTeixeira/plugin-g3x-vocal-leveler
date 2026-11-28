# Estado da implementação

**Etapa:** protótipo M1 concluído; M2 em validação.

## Implementado

- Detector de energia de curto prazo, ganho limitado e suavizado, piso de atividade e link estéreo.
- Biblioteca DSP C++20 separada do JUCE, com teste CTest.
- Processor JUCE com parâmetros automatizáveis, estado versionado, suporte mono/estéreo, VST3 e Standalone.
- Editor genérico do JUCE para operar o protótipo e testar integração com host.

## Antes de M3 e beta

- Detector vocal mais seletivo, medição de pumping e UI própria.
- Validar Windows/MSVC e matriz FL Studio, desempenho, acessibilidade e escuta nivelada.
- Cumprir todos os itens restantes do [checklist](RELEASE_CHECKLIST.md).

A interface genérica é provisória. As imagens em `references/` são materiais de pesquisa; a interface final será original G3X.
