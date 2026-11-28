# Contrato de parâmetros e preparação beta

IDs e valores atuais são os usados pelo estado serializado versão 1. Alterações futuras exigem migração explícita de sessão.

| ID | Nome | Tipo | Faixa ou opções | Padrão |
| --- | --- | --- | --- | --- |
| `targetDbfs` | Target | Float | -30.000000, -12.000000 | -20.000000 |
| `rangeDb` | Range | Float | 3.000000, 18.000000 | 9.000000 |
| `response` | Response | Choice | Calm, Normal, Fast | 1 |
| `activityThresholdDbfs` | Activity floor | Float | -70.000000, -30.000000 | -55.000000 |
| `sensitivity` | Sensitivity | Float | 0.000000, 1.000000 | 0.500000 |
| `outputDb` | Output | Float | -12.000000, 12.000000 | 0.000000 |
| `bypass` | Bypass | Bool | false, true | false |

Presets de fábrica: Default, Gentle, Fast Control. Cada preset parte dos padrões e altera os controles indicados no código. O índice escolhido é salvo no estado; o host recebe as mudanças de parâmetro.

| Preset | Valores alterados em relação ao padrão |
| --- | --- |
| Gentle | `rangeDb` = 5.000000, `response` = 0.000000, `sensitivity` = 0.350000 |
| Fast Control | `rangeDb` = 13.000000, `response` = 2.000000, `sensitivity` = 0.700000 |

Latência declarada: **0 samples**.

Varredura DSP em Release: 44,1/48/96 kHz, blocos 64/256/1024, mono/estéreo e sinais com silêncio, impulso, DC, seno, ruído, extremos, NaN/Inf e parâmetros finitos fora da faixa. Maior uso medido: **0.49% de um núcleo** nesta VM. A medida cobre apenas o motor DSP, sem custo de host, e deve ser repetida no equipamento de release.

Pico RSS do processo de varredura nesta VM: **4.4 MiB** (inclui runtime e processo).

Resultados completos: [validação de 28/11/2026](validation/2026-11-28/VALIDATION_RESULTS.md).
