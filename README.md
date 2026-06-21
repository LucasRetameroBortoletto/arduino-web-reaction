# ⚡ Jogo de Tempo de Reação (Reaction Tester)

Este projeto é um sistema interativo para testar e medir o tempo de reação de um usuário. Ele combina componentes de hardware controlados por um **Arduino** com uma interface de usuário moderna no navegador utilizando a **Web Serial API** para comunicação em tempo real.

## 🚀 Funcionalidades

- **Ciclo de Inicialização:** LEDs piscam indicando que o sistema está pronto e aguardando o início do jogo.
- **Sistema Anti-Queima (Jump-start protection):** O sistema detecta se o botão foi pressionado antes da hora (durante o sinal vermelho) e aciona um alerta visual (piscar de LEDs + aviso na tela).
- **Tempo de Espera Aleatório:** O tempo entre o sinal de preparação e a largada (LED verde) é gerado de forma pseudo-aleatória (entre 1,5s e 5s) usando ruído analógico como semente (`randomSeed`).
- **Medição de Alta Precisão:** Calcula o tempo de reação em milissegundos utilizando a função `millis()` do Arduino.
- **Conexão Web Direta:** Interface web limpa e responsiva que se conecta diretamente à porta serial do Arduino sem a necessidade de servidores intermediários.

## 📸 Demonstração

*(Espaço reservado para capturas de tela da interface web e do circuito físico)*
<img width="1366" height="680" alt="image" src="https://github.com/user-attachments/assets/532a5075-3ff8-4be1-a2af-72b0f6b1b2b1" />
<img width="1366" height="683" alt="image" src="https://github.com/user-attachments/assets/b2440c28-b691-481c-b511-b299c0d4b3af" />
<img width="1365" height="682" alt="image" src="https://github.com/user-attachments/assets/f226a42c-b925-4633-a65a-15c0d85b6642" />
*Legenda: Interface gráfica exibindo o status do jogo e o tempo de reação medido.*

## 🛠️ Tecnologias Utilizadas

- **Hardware / Firmware:** C++ (Arduino IDE)
- **Front-end:** HTML5, CSS3 (Estilização moderna com gradientes e transições), JavaScript (Assíncrono, Web Serial API)

## 🔌 Como Configurar

### Hardware (Arduino)
1. Conecte os componentes aos seguintes pinos do seu Arduino:
   - **LED Vermelho 1:** Pino 10
   - **LED Vermelho 2:** Pino 9
   - **LED Verde:** Pino 5
   - **Botão (Push Button):** Pino 2 (configurado como `INPUT_PULLUP`)
2. Conecte o pino analógico **A0** (deixe-o flutuando/desconectado para gerar o ruído aleatório).
3. Abra o arquivo `sketch_jun20a.ino` na Arduino IDE e faça o upload para a sua placa.

### Interface Web
1. Certifique-se de usar um navegador compatível com a **Web Serial API** (como Google Chrome, Microsoft Edge ou Opera).
2. Abra o arquivo `index.html` diretamente no navegador.
3. Clique no botão **CONECTAR**, selecione a porta COM correspondente ao seu Arduino e defina a taxa de transmissão em **9600 baud** se solicitado.

## 🎮 Como Jogar

1. Quando o sistema iniciar, os LEDs vermelho e verde ficarão alternando (modo de espera).
2. Pressione o botão uma vez para iniciar a sequência de largada.
3. Os dois LEDs vermelhos se acenderão.
4. **Fique atento:** Assim que o LED verde acender, pressione o botão o mais rápido possível!
5. Seu tempo de reação será exibido instantaneamente na tela do computador em milissegundos (ms).
6. Se você pressionar o botão antes do LED verde acender, o sistema acusará **"QUEIMOU!"** e reiniciará o ciclo.

---
Desenvolvido como um projeto de integração entre Firmware e Engenharia de Software Web.
