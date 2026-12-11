# [Nome do projeto]

> Um objeto que provoca uma sensação de vigilância e desconforto quando deteta a presença de alguém, para questionar a nossa relação com a tecnologia, a privacidade e o controlo.

![Fotografia principal do protótipo](media/foto-principal.jpg)

**Dupla:** [Filipa Puna] · [Matilde Brandão]\
**Turma:** [TL]\
**Design de Inovação · Exercício Final de Computação Física · ESELx 2026/27**

---

## a) Conceito / Motivação

O objeto surge da intenção de questionar a relação que estabelecemos com a tecnologia e a forma como esta influencia a nossa perceção de privacidade e segurança. Destina-se a qualquer pessoa que interaja com a instalação, colocando-a numa situação em que se sente observada, mesmo sem existir uma vigilância real por parte da câmara. A escolha de utilizar uma câmara visível e um detetor de movimento discreto procura explorar a diferença entre aquilo que vemos e aquilo que desconhecemos, criando uma falsa sensação de controlo e observação.

A intenção é essencialmente artística e expressiva, não procurando resolver um problema concreto, mas provocar desconforto, dúvida e reflexão. Pretende-se que o público questione o funcionamento dos dispositivos tecnológicos que o rodeiam e a facilidade com que acredita estar a ser observado ou controlado. O objeto procura demonstrar que, por vezes, a simples possibilidade de estarmos a ser vigiados é suficiente para condicionar o nosso comportamento, mesmo quando essa vigilância não acontece verdadeiramente.

Como proposta de instalação, queremos convidar o observador a refletir sobre a presença destas tecnologias que nos rodeiam. Desta forma, o visitante entraria num espaço expositivo com várias câmaras espalhadas pelas paredes e teto, todas a apontar para o centro da sala. Enquanto circula no espaço, apercebe-se que os seus movimentos provocam um apito agudo, sem conseguir compreender de onde virá esse som. Ao mesmo tempo, e durante a sua participação na instalação, questiona-se se estará realmente a ser filmado ou se as câmaras estarão desligadas. Para tal efeito, seria necessário um sensor com detecção de movimentos humanos com maior alcance e mais câmaras no espaço.

## b) Referências


- **[ LOZANO-HEMMER- Zoom Pavilion ](https://www.lozano-hemmer.com/zoom_pavilion.php)** — [O que mais nos interessou e inspirou nesta instalação, é a análise e deteção feita pelas câmaras, e que nos é demonstrada ao mesmo tempo, e por estarmos constantemente a ser observados, torna-se desconfortável e inquietante para o espetador.]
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
| D8 | Sensor RCWL-0516 |
| D4 | LED |
| Porta USB do Arduino| Alimentação, carregamento do código e porta série |

## d) MCU + Algoritmo

### Como funciona

O Arduino lê o sensor e avisa o computador pela porta série sempre que o estado do movimento muda. O computador, através de uma página web em p5.js aberta no Chrome, recebe essas mensagens e emite o apito nas colunas.

```cpp
void setup() {
  pinMode(led, OUTPUT);      // initalize LED as an output
  pinMode(sensor, INPUT);    // initialize sensor as an input
  Serial.begin(115200);        // initialize serial
}
void loop(){
  val = digitalRead(sensor);   // read sensor value
  if (val == HIGH) {           // check if the sensor is HIGH
    digitalWrite(led, HIGH);   // turn LED ON
    
    if (state == LOW) {
      Serial.println("Motion detected!"); 
      state = HIGH;       // update variable state to HIGH
    }
  } 
  else {
      digitalWrite(led, LOW); // turn LED OFF
      
      if (state == HIGH){
        Serial.println("Motion stopped!");
        state = LOW;       // update variable state to LOW
    }
  }
}
```

```text
 setup()   (uma vez)
  configura o pino 4 como saída (LED)
  configura o pino 8 como entrada (sensor, porta Grove D8 do shield)
  inicia a porta série a 115200 baud

loop()    (repete continuamente)
  lê o pino 8
  SE o sensor está em HIGH
  ENTÃO acende o LED
        SE o estado anterior era LOW: envia "Motion detected!" e guarda estado = HIGH
  SENÃO apaga o LED
        SE o estado anterior era HIGH: envia "Motion stopped!" e guarda estado = LOW
```
A mensagem só é enviada quando o estado muda, para não repetir o mesmo aviso a cada volta do `loop()`

```cpp
if (linha === 'PIR,1' || /detected/i.test(linha)) { pirAtivo = true; ultimoPir = millis(); }
else if (linha === 'PIR,0' || /stopped/i.test(linha)) { pirAtivo = false; }
const pirSinal = pirAtivo || (agora - ultimoPir) < JANELA_PIR;
if (DETECAO === 'sensor') presente = pirSinal;
if (agora - ultimoTom >= intervalo) {
  toca(f, duracao);
  ultimoTom = agora;
}
```

```text
ao receber "Motion detected!"  →  sensor ativo
ao receber "Motion stopped!"   →  sensor inativo

a cada imagem desenhada:
  SE o sensor está ativo (ou esteve nos últimos 300 ms)
  ENTÃO mantém um apito contínuo de 440 Hz
  SENÃO pára o som
```

### Calibração

[Valores lidos no Serial Monitor e limiares escolhidos.]

| Situação | Valor lido |
|----------|-----------:|
| Sem movimentos à frente do sensor |  LOW (0) Sem mensagens no Serial Monitor  |
| Movimento à frente do sensor | HIGH (1) aparece `Motion detected!` |
| Movimento termina | LOW (0) aparece `Motion stopped!` |
| LED (Pino 4) | Apagado sem movimento e acesso quando o sensor está em HIGH |
| **Limiar escolhido** | **Não aplicável (saída digital)** |

### Código

O código está em [`src/main.cpp`](src/main.cpp) (projeto PlatformIO) e está comentado.

## e) Referências técnicas

- **[All About RCWL-0516 Microwave Radar Motion Sensor](https://projecthub.arduino.cc/tarantula3/all-about-rcwl-0516-microwave-radar-motion-sensor-5aa86d)** — Para dar início ao trabalho, aproveitámos o exemplo de código disponibilizado no site para, principalmente, perceber como funcionava o sensor de movimento RCWL-0516, e como poderia ser usado no nosso trabalho. 
- **[Web Serial (MDN)](https://developer.mozilla.org/en-US/docs/Web/API/Web_Serial_API)** — Utilizámos para perceber como ligar o Chrome ao Arduino pela porta série USB. Usámos para perceber como a página iria receber a mensagem "Motion detected!" e "Motion stopped!" 
- **[Web Audio (MDN)](https://developer.mozilla.org/en-US/docs/Web/API/Web_Audio_API)** — Serviu para criarmos o apito no computador. Usámos também um controlo de volume para o som começar e acabar sem estalidos
- **[p5.js createCapture()](https://p5js.org/reference/p5/createCapture/)** — Usámos para mostrar no ecrã do computador a imagem da Webcam.
- **[PlatformIO Docs monitor_speed](https://docs.piolabs.com/reference/platformio-ini/env/monitor-speed)** — Definimos no platform.ini a velocidade da porta série (115200), igual á do código do Arduino
- **[Grove Basae Shield V2](https://wiki.seeedstudio.com/Base_Shield_V2/)** — Ligámos o sensor e o LED ás portas Grove D8 e D4

## Registo do protótipo

[Fotografias do protótipo e vídeo de demonstração (máx. 60 s).]

![Protótipo em uso](media/prototipo-01.jpg)

**Vídeo:** [https://youtu.be/Ol068-DBCZk?is=dTWo9QBZUKSErTXL`]

## Processo

- **Iteração 1:** Primeiramente pretendiamos combinar a câmara externa, um sensor de movimento e um speaker. A ideia seria a câmara detetar o movimento e o sensor confirmar a presença, o speaker que estaria ligado ao Arduino, emitia o som.
- **Iteração 2:** Acabámos por descartar a utilização do speaker e optámos por utilizar as colunas do computador, com um oscilador do navegador. Desta forma simplificámos a montagem, ficando só com o sensor de movimento e a câmara.
- **Iteração 3:** Depois de alguns teste, definimos que o que iria detetar o movimento seria o sensor e não a câmara, provocando mais desconforto ao observador. A câmara continua ligada, no entanto não deteta movimento servindo apenas como objeto que provoca quem por ali passa.
- **Iteração 4:** Para facilitar a conexão dos fios ao Arduino, acrescentámos um Grove Base Shield V2 que permite ligar o sensor com um unico conjunto de fios ao invés de 4 fios soltos nos pinos do Arduino.
- **Iteração 5:** Acrescentámos também um LED ao pino 4, que acende enquanto o sensor deteta movimento. Serve como uma confirmação no circuito para testar o sensor antes de ligar a página.
- **Dificuldades:** Tivemos dificuldade inicial no código porque não entendíamos onde estava o erro, após conversar-mos com o professor entemos oque tinha de alterar e acrescentar e desta forma conseguimos ( ainda com alguma dificuldade e demora) conectar o necessário.

## Uso de IA

Para o trabalho foi usado o Claude (Code), foi uma ajuda muito grande para avançar com o código, e conseguir entender os porquês e como. O main.cpp foi feito através de pesquisa (links mencionados anteriormente) e o resto do código (Index.html...) foi feito através do claude enquanto investigávamos também online, fomos sempre alterando o necessário introduzindo a pesquisa e as nossas perguntas em prompt para o Claude poder refazer o código da forma certa.

## Como reproduzir este projeto

1. Clonar o repositório e abri-lo no VSCode com a extensão **PlatformIO** (**PIO Home → Projects → Add Existing**).
2. Montar o circuito segundo o [esquema](#esquema-do-circuito).
3. Ligar o Arduino por USB e fazer **Upload**.
4. Abrir o **Serial Monitor** (**115200 baud**) e confirmar que aparecem `Motion detected!`e `Motion stopped!`. Depois **fechar o Serial Monitor** para que não ocupe a porta.
5. Ligar a webcam por USB ao computador. Abrir o `index.html` com o Live Server no Chrome ou no Edge.
6. Aceitar o acesso à câmara, escolher a câmara na lista, clicar em "Ligar Arduino" e escolher a porta do Arduino.
7. Passar á frente do sensor, saio um apito do computador sempre que haja movimento.

Guia completo: [Computação Física com Arduino](https://hacktoimprove.com/classes/Recursos/ComputacaoFisicaArduino/)
