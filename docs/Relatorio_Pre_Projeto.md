# Relatório do Pré-Projeto: Smart Pet Feeder com ESP32 e Controle Web

## Resumo

Este pré-projeto propõe o desenvolvimento de um **Alimentador Automático Inteligente para Gatos (Smart Pet Feeder)**. O sistema será baseado no microcontrolador **ESP32** e integrará um **motor** para dispensar o alimento, um **sensor de peso (célula de carga + HX711)** para monitorar o estoque e um **sensor de temperatura (DHT11)** para monitorar o ambiente. O principal diferencial é a interface de controle via **página web**, que permitirá ao usuário configurar o agendamento de porções (horário e quantidade) e realizar a alimentação manual.

**Palavras-chave:** ESP32, IoT, Smart Pet Feeder, HX711, Servo Motor, Web Server.

## 1. Aspectos da Aplicação

O projeto visa fornecer uma solução automatizada e inteligente para a alimentação de animais de estimação, focando em gatos. A aplicação demonstra a integração de sistemas embarcados com a Internet das Coisas (IoT), permitindo o controle preciso de porções e o monitoramento remoto.

O sistema deve ser capaz de:
1.  Dispensar porções de alimento através do acionamento de um motor.
2.  Medir o peso do alimento restante no reservatório.
3.  Monitorar a temperatura ambiente.
4.  Permitir a configuração de agendamentos de alimentação via interface web.
5.  Sincronizar o horário do agendamento via Network Time Protocol (NTP).

## 2. Componentes de Hardware

Os seguintes componentes serão utilizados:

| Componente | Especificação | Função no Projeto |
| :--- | :--- | :--- |
| **Placa ESP32** | ESP32-WROOM-32 | Microcontrolador principal, responsável pelo controle de todos os sensores, motor e hospedagem do servidor web. |
| **Motor de Dispensa** | Servo Motor (SG90 ou similar) | Atuador para abrir e fechar a comporta de dispensa de alimento. |
| **Sensor de Peso** | Célula de Carga + Módulo HX711 | Medição precisa do peso do alimento no reservatório e do peso dispensado. |
| **Sensor de Temperatura** | DHT11 | Medição da temperatura e umidade ambiente. |
| **Fonte de Alimentação** | 5V/2A | Alimentação do ESP32 e do servo motor. |
| **Protoboard, Jumpers** | Diversos | Montagem e conexão dos componentes. |

## 3. Componentes de Software

O desenvolvimento será realizado na plataforma Arduino IDE, utilizando C/C++. O sistema web será hospedado diretamente no ESP32.

| Biblioteca | Função |
| :--- | :--- |
| `<WiFi.h>` | Conexão do ESP32 à rede Wi-Fi. |
| `<WebServer.h>` | Implementação do servidor web para servir a interface e receber comandos. |
| `<NTPClient.h>` | Sincronização da hora via NTP para agendamento preciso. |
| `<Servo.h>` | Controle do Servo Motor para a dispensa de alimento. |
| `<HX711.h>` | Comunicação e leitura de dados do módulo HX711 (sensor de peso). |
| `<DHT.h>` | Leitura de dados do sensor de temperatura DHT11. |

O sistema web será composto por HTML, CSS e JavaScript, permitindo a interação do usuário com o ESP32 para:
*   Visualizar dados dos sensores (peso, temperatura).
*   Configurar horários de alimentação (agendamento).
*   Acionar a dispensa de alimento manualmente.

## 4. Nível de Conhecimento

O projeto exige um nível intermediário de conhecimento em programação embarcada e redes, especialmente na integração de múltiplos sensores e na implementação de um servidor web funcional com agendamento baseado em tempo real (NTP). O foco será no aprendizado da gestão de tempo (NTP), calibração de sensores (HX711) e controle de atuadores (Servo).

## 5. Resultados Esperados

O projeto pretende demonstrar:
*   A integração de um sistema de medição de peso (HX711) para controle de estoque e porções.
*   A implementação de um servidor web robusto no ESP32 para controle remoto.
*   A utilização do protocolo NTP para agendamento preciso de eventos.
*   Um protótipo funcional capaz de dispensar porções programadas e monitorar o ambiente.

## 6. Análise e Gerenciamento de Riscos

| Risco | Descrição | Plano de Mitigação | Plano de Contingência |
| :--- | :--- | :--- | :--- |
| **Risco de Hardware** | Falha na calibração do sensor de peso HX711, resultando em porções imprecisas. | Testes de calibração rigorosos e uso de múltiplas amostras para média. | Dispensar o alimento por tempo fixo de acionamento do motor, em vez de por peso. |
| **Risco de Software** | Falha na conexão Wi-Fi ou na sincronização NTP, impedindo o agendamento. | Implementar lógica de reconexão automática e usar a hora local do ESP32 como fallback. | Permitir a alimentação manual via botão físico (fallback). |
| **Risco Mecânico** | Motor de dispensa emperra ou não consegue mover o alimento. | Utilizar um motor com torque adequado e projetar um mecanismo de dispensa simples e robusto (ex: rosca ou comporta giratória). | Notificar o usuário via página web sobre a falha na dispensa. |

## 7. Cronograma

| Etapa | Semana | Período |
| :--- | :--- | :--- |
| Definição do Escopo e Componentes | Semana 1 | 06/10 a 10/10 |
| Leitura de datasheets / Levantamento de requisitos | Semana 2 | 13/10 a 17/10 |
| Montagem do circuito / Testes de conexão SPI / Desenvolvimento do código inicial | Semana 3 | 20/10 a 24/10 |
| Melhorias e Debugs do código / Documentação inicial | Semana 4 | 27/10 a 31/10 |
| Criação da página web de controle | Semana 5 | 03/11 a 07/11 |
| Integração entre o web server e o sistema de dispensa | Semana 6 | 10/11 a 14/11 |
| Testes e ajustes | Semana 7 | 17/11 a 21/11 |}],path:

## 8. Habilidades Desenvolvidas

*   Programação de sistemas embarcados com ESP32 (C/C++).
*   Integração e calibração de sensores analógicos de alta precisão (HX711).
*   Implementação de servidores web e comunicação HTTP em microcontroladores.
*   Gestão de tempo real e agendamento de tarefas (NTP).
*   Controle de atuadores (Servo Motor) para tarefas mecânicas.
*   Desenvolvimento de interface web responsiva (HTML/CSS/JS).
