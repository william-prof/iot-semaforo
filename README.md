# Semáforo Inteligente com ESP8266 (NodeMCU)

Este projeto, desenvolvido para a Aula 2, demonstra a criação de um semáforo inteligente para pedestres usando um ESP8266.

## Funcionalidade

O sistema opera da seguinte forma:

1.  **Estado Padrão:** O semáforo de veículos permanece verde, e o de pedestres, vermelho, priorizando o fluxo de carros.
2.  **Solicitação do Pedestre:** Um pedestre pressiona um botão para solicitar a travessia.
3.  **Ciclo de Travessia:** O sistema inicia uma sequência segura:
    *   O sinal do carro passa de verde para amarelo e, em seguida, para vermelho.
    *   O sinal do pedestre passa de vermelho para verde, permitindo a travessia por um tempo determinado.
4.  **Retorno ao Normal:** Após o tempo de travessia, o sinal do pedestre volta para o vermelho, e o do carro volta a ser verde.

## Como Usar

1.  **IDE do Arduino:** O código deve ser aberto na IDE do Arduino com o suporte para placas ESP8266 instalado.
2.  **Monte o Circuito:** Usando uma protoboard, conecte os componentes ao seu NodeMCU.

## Esquema de Montagem

- **Resistores:** Use resistores de 220Ω para cada LED.
- **LEDs:** O terminal mais longo (anodo) é o positivo, o mais curto (catodo) é o negativo.
- **GND:** Conecte um pino GND da placa a uma das linhas de alimentação da protoboard (geralmente a azul) para usar como terra comum.

| Componente              | Conexão                                       |
| ----------------------- | --------------------------------------------- |
| **Semáforo Carros**     |                                               |
| LED Verde (Carros)      | Anodo -> Resistor -> Pino **D3**. Catodo -> GND. |
| LED Amarelo (Carros)    | Anodo -> Resistor -> Pino **D2**. Catodo -> GND. |
| LED Vermelho (Carros)     | Anodo -> Resistor -> Pino **D1**. Catodo -> GND. |
| **Semáforo Pedestres**  |                                               |
| LED Verde (Pedestres)   | Anodo -> Resistor -> Pino **D6**. Catodo -> GND. |
| LED Vermelho (Pedestres)  | Anodo -> Resistor -> Pino **D5**. Catodo -> GND. |
| **Botão**                 |                                               |
| Botão de Travessia      | Um terminal no Pino **D7**, outro no **GND**.    |
3.  **Upload:** Conecte o ESP8266 ao computador, selecione a porta e a placa corretas na IDE e faça o upload do código.
4.  **Teste:** Pressione o botão para ver o sistema em ação.
