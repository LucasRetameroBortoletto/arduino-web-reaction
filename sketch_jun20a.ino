//escopo p/ pinos
const int ledVermelho1 = 10;
const int ledVermelho2 = 9;
const int ledVerde = 5;
const int botao = 2;

//escopo variaveis globais
unsigned long end;
unsigned long begin;
unsigned long tempoDeReacao;
bool jogoAtivo;
bool queimou;
int tempoDeEspera;
unsigned long inicioTempoDeEspera;
bool esperandoLargada;
bool botaoAnterior = HIGH; // por causa do INPUT_PULLUP, solto = HIGH -/- resolve um bug grave -- deu certo😁 -/-  é alterada ao final da funcao pressBotao
bool jogoFinalizado = true; //começa como true p/ esperar o clique do botao 
long unsigned timerPisca = 0; 
bool estadoLedPisca = false;

//escopo p/ funções
void ligaLedVerde();
void largada();
void pressBotao();
void espera();
void queimaLargada();
//===============================================================//

//função main 
void setup()
{
  //inicialização padrão
	pinMode(ledVermelho1, OUTPUT);
  pinMode(ledVermelho2, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(botao, INPUT_PULLUP);
  Serial.begin(9600);
  
  randomSeed(analogRead(A0)); //para random // explicação: "esse pino em especifico gera pequenos ruidos eletricos ao colocarmos esses ruidos em radomseed conseguimos trocar o embaralhador pseudologico de random(), ou apenas confia 🧐"
  Serial.println("Pressione o botao para dar largada");
}
//===============================================================//
void loop(){
  //espera o clique do botao para iniciar o jogo -/- a variavel é iniciado como true e é att novamente p/ true sempre após "pressbotao()"
  if (jogoFinalizado) {
    if (millis() - timerPisca >= 700 ) {
      timerPisca = millis(); //att o "timer" com o tempo atual de millis()
      estadoLedPisca = !estadoLedPisca; //invertemos o estado de false para true ou o contrario 
        if (estadoLedPisca == true) {
          digitalWrite(ledVerde, LOW);
          digitalWrite(ledVermelho1, HIGH);
          digitalWrite(ledVermelho2, HIGH);

        } else {
          digitalWrite(ledVerde, HIGH);
          digitalWrite(ledVermelho1, LOW);
          digitalWrite(ledVermelho2, LOW);
        }
    }
    int estadoBotao = digitalRead(botao);
      if (estadoBotao == LOW && botaoAnterior == HIGH) {
        //certifica dos leds estarem desligados antes do inicio do jogo 
        digitalWrite(ledVerde, LOW);
        digitalWrite(ledVermelho1,LOW);
        digitalWrite(ledVermelho2, LOW);
        delay(1000);
        jogoFinalizado = false; //destrava o jogo 
        largada(); //inicia o jogo chamando a funcao largada
      }
    botaoAnterior = estadoBotao; //feat: "isso funciona e nao lembro porque, deu certo 👩‍👧‍👧"
        //no caso vai ficar como LOW OU HIGH pois é a variação literal do estado do botao -/- na pratica isso impede que as funções quebrem caso o botao seja pressionado de forma continua 
    return; //impede desnessariamente o codigo de rodar inteiro atoa -/- good demais
  }
  //testa a queima da largada, caso sim, chama novamente a funcao largada internamente 
  queimaLargada();
  //espera faz o papel de "calcular" o tempo decorrido entre o ultimo led vermelho e o led verde -/- chama internamente ligaLedVerde
  espera();
  //para quando botao pressionado
  pressBotao(); //supostamente para o processo do sistema alem de calcular e mostrar o tempo

  botaoAnterior = digitalRead(botao);
}
//===============================================================//
void ligaLedVerde() {
  digitalWrite(ledVerde, HIGH);
  begin = millis(); //guarda/"inicia o timer"
  jogoAtivo = true; //"segurança" p/ o pressionar do botao
  esperandoLargada = false;
  digitalWrite(ledVermelho1, LOW);
  digitalWrite(ledVermelho2, LOW);
}
//inicia a largada -/- dois leds vermelhos
void largada() {
  tempoDeEspera = random(1500, 5000); //gera um numero aleatorio dentro do range e o guarda  
  jogoAtivo = false;
  queimou = false;//att queimou para false 
  esperandoLargada = true; 
  digitalWrite(ledVermelho1, HIGH);
  //trocando delay
  unsigned long timerParaPrimeiroLed = millis();
  while(millis() - timerParaPrimeiroLed < 2500) {
    queimaLargada(); //verifica a queima de largada entre os dois primeiros leds
    botaoAnterior = digitalRead(botao); //para nao bugar tudo 

      if (queimou == true) {
        return; // impede que o led 2 acenda pra nada
      }
  }
  digitalWrite(ledVermelho2, HIGH);
  inicioTempoDeEspera = millis(); // guardar o tempo de espera desde o inicio da operação -/- sera usado em "espera()"
}
void pressBotao() {
  int estadoBotao = digitalRead(botao); // le o estado do botao
  if (estadoBotao == LOW && botaoAnterior == HIGH && jogoAtivo == true) { // jogo ativo é iniciado na funcao ligaLedVerde
    end = millis(); //guarda o momento em que o botao foi pressionado em relação a "begin/millis"
    digitalWrite(ledVerde, LOW);
    jogoAtivo = false; //"encerra" jogoAtivo quando pressionado o botao
    tempoDeReacao = end - begin; //calcula o tempo de reação com base nas variaveis com milli()
    Serial.println(tempoDeReacao); 
    jogoFinalizado = true; // encerra forçadamente a partida 
  }
}
//void espera é o responsalvel pelo timer random e por ligar o led verde em sequencia //localizado dentro de largada
void espera() {
  if (jogoAtivo == false && esperandoLargada == true && millis() - inicioTempoDeEspera >= tempoDeEspera) { //tempo de espera é o valor sorteado em setup -/- inicioTem... é inicado em "largada()" -/- jogoAtivo para "and" apenas impede que a função rode em loop no loop 🤔
    ligaLedVerde(); //chama a funcao descrita -/- antes estava na funcao "loop"
  }
}

void queimaLargada() {
  int estadoBotao = digitalRead(botao); //le o estado do botao
  if (estadoBotao == LOW && botaoAnterior == HIGH && esperandoLargada == true) { //esperando largada é desligada na funcao "ligaLedVerde"
    Serial.println("QUEIMOU");
    for (int i = 0; i < 3; i++) {
    digitalWrite(ledVermelho1, HIGH);
    digitalWrite(ledVermelho2, HIGH); 
    delay(100);
    digitalWrite(ledVermelho1, LOW);
    digitalWrite(ledVermelho2, LOW);
    delay(100);
    }
    delay(1500);
    queimou = true; 
    esperandoLargada = false;
    delay(1500);
    jogoFinalizado = true; //volta para o inicio do jogo
  } 
}
