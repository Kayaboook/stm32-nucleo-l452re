# STM32 NUCLEO-L452RE-P: do LED ao PWM

Cinco programas em C para a placa NUCLEO-L452RE-P (STM32L452RET6P), do primeiro LED a piscar até um menu de comandos por porta série com DAC, ADC e PWM. Feitos com STM32CubeIDE e a biblioteca HAL.

## Programas

| Pasta | O que faz |
|---|---|
| `01-piscar-led` | Pisca o LED da placa (PB13), 500 ms ligado e 500 ms desligado. |
| `02-dois-flashes` | Dois flashes de 200 ms, uma pausa, e repete a cada segundo. |
| `03-botao` | Usa a entrada do botão B1 (PC13) para decidir se o LED pisca depressa. |
| `04-interruptores` | Três LEDs externos, cada um com o seu interruptor. Um quarto interruptor faz piscar os três em conjunto. |
| `05-menu-uart` | Menu por porta série que controla LEDs, DAC, ADC e PWM. |

## O menu por porta série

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

## Como compilar

Os drivers da ST não estão incluídos, para o repositório ficar leve.

1. No STM32CubeIDE, importa a pasta do programa: **File > Import > Existing Projects into Workspace**.
2. Abre o ficheiro `.ioc` e gera o código. O CubeMX volta a criar a pasta `Drivers`.
3. Compila e corre na placa.

No `05-menu-uart`, ativa o suporte de `float` no `printf` (`-u _printf_float`).

## Autores

Echarme Kaya e Daizi Monteiro. Trabalhos práticos de Sistemas Embebidos, Licenciatura em Engenharia Eletrotécnica e das Telecomunicações, EST, Castelo Branco, 2026/2027.
