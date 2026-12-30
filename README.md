# STM32 NUCLEO-L452RE-P: do LED ao PWM

Cinco programas em C para a placa NUCLEO-L452RE-P (STM32L452RET6P), do primeiro LED a piscar até um menu de comandos por porta série com DAC, ADC e PWM. Feitos com STM32CubeIDE e a biblioteca HAL.

O que era pedido em cada trabalho está em [docs/enunciado.md](docs/enunciado.md).

## Programas

| Trabalho | Pasta | O que faz |
|---|---|---|
| TP2 | [`01-piscar-led`](01-piscar-led) | Pisca o LED da placa (PB13), 500 ms ligado e 500 ms desligado. |
| TP2 | [`02-dois-flashes`](02-dois-flashes) | Dois flashes de 200 ms, uma pausa, e repete a cada segundo. |
| TP2 | [`03-botao`](03-botao) | Usa a entrada do botão B1 (PC13) para decidir se o LED pisca depressa. |
| TP2 | [`04-interruptores`](04-interruptores) | Três LEDs externos, cada um com o seu interruptor. Um quarto interruptor faz piscar os três em conjunto. |
| **TP3 e TP4** | [`05-menu-uart`](05-menu-uart) | Menu por porta série que controla LEDs, DAC, ADC e PWM. |

## O menu por porta série (TP3 e TP4)

O TP4 continua o projeto do TP3, por isso os dois estão no mesmo programa. Os comandos `0` a `4` são do TP3. Os comandos `5` a `8` e `g` são do TP4.

Liga a placa por USB e abre um terminal série a **115200 bps, 8N1**.

| Comando | Ação |
|---|---|
| `0` | Desliga todos os LEDs |
| `1` | Troca o estado do LED vermelho |
| `2` | Pisca o LED verde 4 vezes |
| `3` | Pisca todos os LEDs 30 vezes em 2 segundos |
| `4` | Mostra o estado do LED vermelho |
| `5` | Aumenta e diminui o brilho de um LED com o DAC |
| `6` | Lê a temperatura de um sensor LM335 |
| `7` | Lê um potenciómetro e ajusta o brilho do LED |
| `8` | Aumenta e diminui o brilho de um LED com PWM |
| `g` | Gera uma onda sinusoidal ou em dente de serra. O botão azul escolhe qual |

Os comandos `5`, `7`, `8` e `g` correm em ciclo contínuo. Para voltar ao menu, faz reset à placa.

### Ligações

| Pino | Função |
|---|---|
| PA2, PA3 | USART2, para o terminal |
| PC9, PB7, PB8 | LEDs vermelho, verde e amarelo |
| PA4 | Saída do DAC1 |
| PC0 | Entrada do ADC1 (LM335 ou potenciómetro) |
| PA1 | PWM do TIM2, canal 2 |
| PC13 | Botão azul |

## Como foi feito

**1. Entradas e saídas (01 a 04).** Começámos pelo LED da placa e por tempos fixos com `HAL_Delay`. Depois juntámos o botão e, por fim, três LEDs externos com resistências de 560 Ω e quatro interruptores. Durante os testes seguimos as variáveis na janela *Expressions* do STM32CubeIDE.

![Ligações dos LEDs e dos interruptores](imagens/ligacoes-interruptores.png)

**2. Falar com o computador (05).** As funções `WRITE_UART` e `READ_UART` enviam e recebem texto pela USART2. A leitura é feita caracter a caracter até ao fim da linha, sem ultrapassar o tamanho do buffer. O primeiro caracter recebido escolhe o comando do menu.

**3. Gerar sinais com o DAC.** A função `WRITE_DAC` recebe um valor entre 0 e 1 e converte-o para a escala de 12 bits (0 a 4095), ou seja, de 0 V a cerca de 3,3 V no pino PA4.

| Sinusoidal, 4 Hz | Dente de serra, 50 Hz |
|---|---|
| ![Onda sinusoidal no osciloscópio](imagens/onda-sinusoidal.png) | ![Onda em dente de serra no osciloscópio](imagens/onda-dente-de-serra.png) |

Os degraus da onda em dente de serra vêm dos 10 passos usados em cada período.

**4. Ler sensores com o ADC.** O LM335 dá 10 mV por kelvin, por isso a leitura passa de milivolts para kelvin e depois para graus Celsius. O mesmo canal serve para o potenciómetro, trocando apenas o cabo.

**5. PWM com o TIM2.** Mudámos a largura do impulso e medimos o resultado no osciloscópio.

| 3% | 58% | 92% |
|---|---|---|
| ![PWM a 3%](imagens/pwm-3.png) | ![PWM a 58%](imagens/pwm-58.png) | ![PWM a 92%](imagens/pwm-92.png) |

## O que melhorar

Os comandos em ciclo contínuo bloqueiam o menu. O próximo passo é usar interrupções na UART, para se poder sair de um modo sem fazer reset.

## Como compilar

Os drivers da ST não estão incluídos, para o repositório ficar leve.

1. No STM32CubeIDE, importa a pasta do programa: **File > Import > Existing Projects into Workspace**.
2. Abre o ficheiro `.ioc` e gera o código. O CubeMX volta a criar a pasta `Drivers`.
3. Compila e corre na placa.

No `05-menu-uart`, ativa o suporte de `float` no `printf` (`-u _printf_float`).

## Autores

Echarme Kaya e Daizi Monteiro. Trabalhos práticos de Sistemas Embebidos, Licenciatura em Engenharia Eletrotécnica e das Telecomunicações, EST, Castelo Branco, 2026/2027.
