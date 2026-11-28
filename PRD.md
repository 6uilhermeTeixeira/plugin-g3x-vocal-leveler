# G3X Vocal Leveler — Product Requirements Document

| Campo | Definição |
| --- | --- |
| Versão | 0.1.0 |
| Status | Protótipo funcional; validação e preparação para beta em andamento |
| Target | C++20, JUCE com versão fixada, CMake |
| Entrega inicial | VST3 64-bit Windows; Standalone e Linux para desenvolvimento |

## 1. Visão e posição na coleção

Nivelador automático de voz que reduz trabalho manual de fader sem comprimir transientes de forma agressiva.

**Usuários:** Cantores, locutores, podcasters e editores de diálogo.

**Complemento ao catálogo atual:** O Vox Comp e o Compressor controlam dinâmica; este plugin move o ganho de frases para nivelar voz.

A referência funcional é [Vocal Rider](https://www.waves.com/plugins/vocal-rider). Seu algoritmo, valores,
interface e resultado sonoro não definem o G3X.

## 2. Objetivos

- Entregar a função central com fluxo rápido e resultado controlável.
- Preservar sessões com IDs estáveis, automação e estado versionado.
- Suportar mono e estéreo com comportamento documentado.
- Garantir bypass sem clique, saída finita, latência correta e tempo real.
- Avaliar qualidade por medidas e escuta nivelada, além de validadores.

## 3. Controles públicos da versão 0.1

Os IDs, faixas e padrões da versão 0.1 estão fixados no [contrato de parâmetros](docs/PARAMETER_CONTRACT.md). Alterações futuras exigem migração explícita do estado.

- Alvo de nível de curto prazo entre -30 e -12 dBFS e faixa máxima de atuação de ±3 a ±18 dB.
- Resposta Calm, Normal ou Fast e limiar de atividade vocal entre -70 e -30 dBFS.
- Sensitivity, output de -12 a +12 dB e bypass; padrões finais serão calibrados no protótipo.

Cada controle terá valor legível, unidade quando aplicável, padrão definido,
automação suavizada e restauração exata de estado.

## 4. Processamento proposto

- Detecção de nível e atividade independente do ganho aplicado.
- Lei de ganho com histerese, limites de subida/descida e suavização por frase.
- Bloquear aumento de ganho quando não há voz; canais estéreo linkados.

O callback de áudio não poderá alocar memória, acessar disco/rede, usar mutex,
registrar logs ou chamar UI. Meta inicial: 44,1–192 kHz, buffers de 16–2048
amostras, com testes também para bloco vazio e tamanho variável. Mudança de
topologia ou latência deve ser informada corretamente ao host.

## 5. Interface

Alvo, faixa permitida e ganho aplicado sempre visíveis, com histórico curto dos movimentos.

A janela será redimensionável, HiDPI, navegável por teclado, com foco visível e
nomes acessíveis. A arte e composição serão G3X originais.

## 6. Testes e aceitação

- Usar degraus de nível e pausas para medir convergência ao alvo sem elevar ruído.
- Checar transientes isolados, fala baixa, limites de ganho e ausência de pumping.
- Salvar e reabrir sessão com alvo, resposta e faixa idênticos.

- Testes DSP em silêncio, impulso, DC, ruído, extremos e parâmetros inválidos,
  em mono e estéreo; nunca produzir NaN ou Inf.
- Builds Linux Debug/Release e Windows Release via MSVC.
- CTest, pluginval strictness 5 e Steinberg VST3 Validator aprovados.
- FL Studio Windows: 44,1/48/96 kHz, buffers 64/256/1024, automação, bypass,
  presets, salvar/reabrir, mono/estéreo e CPU.
- Escuta nivelada documentada com pelo menos três fontes adequadas.

## 7. Limites e riscos

**Fora do primeiro release:** Separação de fontes, reconhecimento de fala e escrita de automação na DAW.

**Riscos do protótipo:** Distinguir voz baixa de ruído e evitar movimentos audíveis nas pausas.

## 8. Marcos e decisões pendentes

1. M0: confirmar PRD, nome, arquitetura, faixas, CPU/latência e métricas.
2. M1: DSP independente de JUCE, sinais de teste e parâmetros estáveis.
3. M2: VST3/Standalone, estado, automação, tempo real e presets originais.
4. M3: UI G3X, medidores, HiDPI e acessibilidade.
5. M4: CI MSVC, artefato Windows e validação no FL Studio.
6. M5: regressão, pluginval, Steinberg, escuta, desempenho e pacote beta.

## 9. Fontes

- [Página oficial do produto de referência](https://www.waves.com/plugins/vocal-rider)
- [Imagem oficial usada para pesquisa](https://media.wavescdn.com/images/products/plugins/600/vocal-rider.png)
- [Registro de origem e SHA-256](docs/references/README.md)

Consultadas em 28 de novembro de 2026.

## Critérios locais de preparação beta (28/11/2026)

- Três programas: Default e dois presets G3X documentados no [contrato de parâmetros](docs/PARAMETER_CONTRACT.md).
- Latência declarada: 0 samples. O alinhamento deve continuar correto em todos os modos.
- Meta provisória de motor DSP nesta VM: até 5% de um núcleo na varredura Release de 44,1/48/96 kHz, 64/256/1024 amostras e mono/estéreo. Pior caso medido: 0.49%.
- Gates de formato: CTest Debug/Release, pluginval strictness 5, Steinberg Validator e CI Windows Release.
- Validação em FL Studio, escuta e revisão manual da interface permanecem necessárias para distribuição beta.
