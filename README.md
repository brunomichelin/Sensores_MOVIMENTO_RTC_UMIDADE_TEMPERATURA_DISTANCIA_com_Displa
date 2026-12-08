# Sensores: movimento, RTC, umidade, temperatura e distância

Projeto Arduino para leitura integrada de sensores e apresentação das informações em um display LCD I2C. O código foi desenvolvido para a plataforma **Arduino Mega 2560 (ATmega2560)** e é compatível com projetos simulados no Arduino Mocks.

## Funcionalidades

- Detecção de movimento por sensor digital conectado ao pino `13`.
- Exibição da data e hora fornecidas pelo módulo RTC DS1307.
- Leitura de umidade e temperatura pelo sensor DHT11 no pino analógico `A0`.
- Medição de distância por sensor ultrassônico HC-SR04 nos pinos `11` (TRIG) e `12` (ECHO).
- Exibição das informações em um display LCD I2C de 20 x 4 caracteres.
- Alerta sonoro por buzzer ativo quando um objeto está a menos de 10 cm do sensor ultrassônico.

## Componentes

| Componente | Modelo | Conexão no projeto |
|---|---|---|
| Microcontrolador | Arduino Mega 2560 / ATmega2560 | — |
| RTC | DS1307 | Barramento I2C (`SDA`, `SCL`) |
| Display | LCD I2C 20 x 4 | Endereço `0x27` |
| Sensor de movimento | Sensor digital PIR | Pino `13` |
| Umidade e temperatura | DHT11 | Pino `A0` |
| Sensor de distância | HC-SR04 | TRIG `11`, ECHO `12` |
| Buzzer | Buzzer ativo | Pino `10` |

## Conexões

| Componente | Pino do componente | Pino do Arduino |
|---|---:|---:|
| Sensor PIR | SAÍDA | `13` |
| DHT11 | DATA | `A0` |
| HC-SR04 | TRIG | `11` |
| HC-SR04 | ECHO | `12` |
| Buzzer | SINAL | `10` |
| LCD I2C | SDA | `SDA` |
| LCD I2C | SCL | `SCL` |
| RTC DS1307 | SDA | `SDA` |
| RTC DS1307 | SCL | `SCL` |

> Alimente os módulos conforme suas especificações. O DHT11 aceita normalmente 3,3 V ou 5 V, e o HC-SR04 deve ser alimentado com 5 V.

## Informações no display

- **Linha 1:** `MOVIMENTO!` ou `SEM MOVIMENTO!`.
- **Linha 2:** data e hora no formato `DD/MM/AAAA HH:MM:SS`.
- **Linha 3:** umidade e temperatura no formato `U:xx.x% T:xx.x*C`.
- **Linha 4:** distância em centímetros no formato `Dist: xx cm`.

Caso o DHT11 não consiga fornecer uma leitura válida, o display mostra `DHT Erro!`.

## Bibliotecas necessárias

Instale as seguintes bibliotecas pela IDE Arduino:

- `RTClib`
- `LiquidCrystal_I2C`
- `DHT sensor library`
- `Ultrasonic`
- `Adafruit Unified Sensor` — necessária pela biblioteca DHT

Também é necessário que a biblioteca `Ultrasonic` disponibilize `Ultrasonic::CM`.

## Como usar

1. Instale o [Arduino IDE](https://www.arduino.cc/en/software).
2. Instale as bibliotecas listadas acima.
3. Conecte os componentes conforme a tabela de conexões.
4. Abra o arquivo `Sensores_MOVIMENTO_RTC_UMIDADE_TEMPERATURA_DISTANCIA_com_Displa.ino` no Arduino IDE.
5. Selecione **Arduino Mega or Mega 2560** em **Placa**.
6. Selecione a porta serial correspondente ao Arduino.
7. Faça o upload do código.
8. Observe os dados no LCD. A porta serial é configurada em `9600 baud`.

Na primeira inicialização em que o RTC não estiver em funcionamento, o código ajusta automaticamente o relógio para a data e hora de compilação da aplicação.

## Estrutura do projeto

```text
.
├── README.md
└── Sensores_MOVIMENTO_RTC_UMIDADE_TEMPERATURA_DISTANCIA_com_Displa.ino
```

## Comportamento do alerta

Quando a distância medida é inferior a `10 cm`, o buzzer fica ligado por `500 ms` e a leitura é atualizada a cada segundo. Ajustes no limite e no intervalo podem ser feitos nas constantes e nas chamadas de `delay()` presentes no código.

## Observações

- O projeto assume que o LCD I2C utiliza o endereço `0x27`. Se necessário, altere-o na linha:

  ```cpp
  LiquidCrystal_I2C lcd(0x27, 20, 4);
  ```

- Se o RTC não puder ser inicializado, o programa informa `RTC Off!` e permanece em espera.
- A precisão e a estabilidade das leituras dependem da qualidade dos módulos e das conexões.
