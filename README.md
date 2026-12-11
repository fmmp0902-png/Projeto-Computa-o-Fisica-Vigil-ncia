# [Nome do projeto]

> [Um objeto que provoca uma sensação de vigilância e desconforto quando deteta a presença de alguém, para questionar a nossa relação com a tecnologia, a privacidade e o controlo.]

![Fotografia principal do protótipo](media/foto-principal.jpg)

**Dupla:** [Filipa Puna] · [Matilde Brandão]\
**Turma:** [TL]\
**Design de Inovação · Exercício Final de Computação Física · ESELx 2026/27**

---

## a) Conceito / Motivação

O objeto surge da intenção de questionar a relação que estabelecemos com a tecnologia e a forma como esta influencia a nossa perceção de privacidade e segurança. Destina-se a qualquer pessoa que interaja com a instalação, colocando-a numa situação em que se sente observada, mesmo sem existir uma vigilância real por parte da câmara. A escolha de utilizar uma câmara visível e um detetor de movimento discreto procura explorar a diferença entre aquilo que vemos e aquilo que desconhecemos, criando uma falsa sensação de controlo e observação.

A intenção é essencialmente artística e expressiva, não procurando resolver um problema concreto, mas provocar desconforto, dúvida e reflexão. Pretende-se que o público questione o funcionamento dos dispositivos tecnológicos que o rodeiam e a facilidade com que acredita estar a ser observado ou controlado. O objeto procura demonstrar que, por vezes, a simples possibilidade de estarmos a ser vigiados é suficiente para condicionar o nosso comportamento, mesmo quando essa vigilância não acontece verdadeiramente.

## b) Referências


- **[ LOZANO-HEMMER- Zoom Pavilion ](https://www.lozano-hemmer.com/zoom_pavilion.php)** — [Oque mais nos interessou e inspirou nesta instalação, é a análise e deteção feita pelas câmaras, e que nos é demonstrada ao mesmo tempo, e por estarmos constantemente a ser observados, torna-se desconfortável e inquietante para o espetador.]
- **[LOZANO-HEMMER- Recognition](https://www.lozano-hemmer.com/recognition.php)** — [Desta peça retirámos como a análise e reconhecimento facial pode ser demonstrada, e da dimensão e potencial que pode ter.]

![Referência visual](media/referencia-01.jpg)

## c) Inputs / Outputs

### Componentes

| Componente | Quantidade | Função no projeto | Input / Output |
|------------|-----------:|-------------------|----------------|
| Arduino UNO R3 | 1 | Microcontrolador (MCU) | — |
| Grove Base Shield V2| [1] | Placa de expansão encaixada no Arduino. Dá conectores Grove de 4 pinos que simplificam as ligações e dispensam a breadboard | — |
| Sensor RCWL-0516 | [1] | Deteta o movimento de pessoas na zona de passagem. Põe o sinal em HIGH enquanto há movimento, e o Arduino lê-o no pino digital 8 (porta Grove D8| Input |
| LED Socket Kit | [1] | Indicador visual: acende (pino 4) enquanto o sensor deteta movimento e apaga quando deixa de detetar
| Output |
| Webcam NGS Megapixel  | [1] | Capta o espaço e mostra-o em tempo real no ecrã do computador. É ligada por USB diretamente no computador e não participa na deteção de movimento de pessoas | Output |
| Colunas do computador | [1] | Emitem o apito contínuo enquanto o sensor deteta o movimento| Output |
| Cabos Grove | [4] | Liga o sensor à porta D8 do shield | — |
| Cabos Grove | [4] | Liga o LED à porta D4 do shield | — |
| Cabo USB A-B | [1] | Liga o Arduino ao computador | — |

### Ligação ao computador (se existir)

| Sentido | O que circula pela porta série | Exemplo |
|---------|--------------------------------|---------|
| Computador → Arduino (input) | Nenhum dado em funcionamento. O cabo USB só alimenta o arduino e serve para carregar o código | - |
| Arduino → Computador (output) | O estado do sensor, sempre que o sensor deteta movimento surge a mensagem `Montion detected!` e que o movimento acaba surge `Motion stopped!` | O programa no Chrome recebe a mensagem e liga ou desliga o apito nas colunas. No ecrã, junto à imagem da webcam aparece o estado (PIR:1 e a última mensagem recebida) |

- **Sketch p5.js:** [link para o repositório]
- **GitHub Pages:** [link para a página]

## Esquema do circuito

[Esquema desenhado (Tinkercad, Fritzing ou à mão) e/ou fotografia legível da montagem. Indicar os pinos usados.]

![Esquema do circuito](media/esquema.png)

| Pino do Arduino | Ligado a |
|-----------------|----------|
| [A0] | [sinal do LDR] |
| [13] | [LED] |
| 5V / GND | [alimentação] |

## d) MCU + Algoritmo

### Como funciona

[Explicar a lógica: o que acontece no `setup()` (uma vez) e a cada volta do `loop()`. Pode ser texto, fluxograma ou pseudocódigo.]

```text
SE [condição, ex.: valor do sensor < limiar]
ENTÃO [ação, ex.: liga o LED]
SENÃO [ação, ex.: desliga o LED]
```

### Calibração

[Valores lidos no Serial Monitor e limiares escolhidos.]

| Situação | Valor lido |
|----------|-----------:|
| [ex.: luz ambiente] | [ ] |
| [ex.: sensor tapado] | [ ] |
| **Limiar escolhido** | **[ ]** |

### Código

O código está em [`src/main.cpp`](src/main.cpp) (projeto PlatformIO) e está comentado.

## e) Referências técnicas

[Outros projetos e soluções semelhantes, tutoriais e documentação usados. Para cada um: link + o que foi aproveitado.]

- **[Título do tutorial / projeto](https://link)** — [o que foi aproveitado: circuito, parte do código, biblioteca…]
- **[Título do tutorial / projeto](https://link)** — [o que foi aproveitado]

## Registo do protótipo

[Fotografias do protótipo e vídeo de demonstração (máx. 60 s).]

![Protótipo em uso](media/prototipo-01.jpg)

**Vídeo:** [link para YouTube / Vimeo, ou ficheiro em `media/`]

## Processo

[Dificuldades, iterações e decisões: o que não funcionou à primeira, o que mudou e porquê. Possível articulação com o projeto (com)FORMA.]

- **Iteração 1:** [ ]
- **Iteração 2:** [ ]

## Uso de IA

[Que ferramentas de IA foram usadas (ChatGPT, Claude, Copilot…) e para quê. Indicar que partes do código ou do texto foram geradas ou assistidas. Se não foi usada, escrever «Não foi usada IA».]

---

## Como reproduzir este projeto

1. Clonar o repositório e abri-lo no VSCode com a extensão **PlatformIO** (**PIO Home → Projects → Add Existing**).
2. Montar o circuito segundo o [esquema](#esquema-do-circuito).
3. Ligar o Arduino por USB e fazer **Upload**.
4. Abrir o **Serial Monitor** (9600 baud) para ver os valores lidos.

Guia completo: [Computação Física com Arduino](https://hacktoimprove.com/classes/Recursos/ComputacaoFisicaArduino/)
