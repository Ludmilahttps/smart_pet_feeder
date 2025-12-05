# Relatório de Projeto Final: Smart Pet Feeder

## Título: Desenvolvimento de um Alimentador Automático Inteligente para Gatos com Controle Web e Monitoramento de Sensores

**Disciplina:** Redes Sem Fio
**Instituição:** Universidade Federal de Santa Catarina (UFSC)
**Autora:** Ludmila Silveira

---

## Resumo Executivo

Este projeto detalha o desenvolvimento de um **Smart Pet Feeder**, um sistema embarcado de Internet das Coisas (IoT) projetado para automatizar e monitorar a alimentação de animais de estimação. O sistema utiliza o microcontrolador **ESP32-C6** como unidade central, integrando um **Servo Motor** para dispensa controlada de ração e um **Sensor de Temperatura e Umidade (DHT11)** para monitoramento ambiental. O projeto aborda desafios específicos de hardware, como conflitos de pinagem USB/JTAG, e implementa uma arquitetura de software robusta baseada em **HTTP** e **NTP**. O controle e a configuração de agendamentos são realizados através de uma **Interface Web Responsiva** hospedada na memória do próprio ESP32, validando a aplicação prática de protocolos de rede sem fio para controle de automação residencial.

**Palavras-chave:** ESP32-C6, IoT, Smart Pet Feeder, DHT11, Servo Motor, Web Server, NTP.

---

## 1. Introdução

O controle da dieta de animais de estimação é crucial para a saúde, sendo a automação da alimentação uma tendência crescente no mercado de *pet care*. Este projeto propõe uma solução tecnológica para a alimentação automatizada, focada na precisão temporal e no controle remoto. O objetivo principal é construir um protótipo funcional que demonstre a integração de subsistemas de sensoriamento, atuação mecânica e controle via rede Wi-Fi, superando desafios de implementação em microcontroladores modernos da arquitetura RISC-V.

### 1.1 Objetivos do Projeto

* **Desenvolver** um sistema embarcado capaz de dispensar porções de ração baseadas em tempo de abertura de comporta.
* **Implementar** um servidor web embarcado para gerenciamento dinâmico de horários (CRUD - Criar, Ler, Atualizar, Deletar).
* **Integrar** o protocolo NTP (*Network Time Protocol*) para garantir pontualidade nos agendamentos, independente do *drift* do relógio interno.
* **Validar** a comunicação de dados de sensores e a atuação remota em tempo real.

---

## 2. Arquitetura de Hardware e Componentes

A arquitetura do sistema foi atualizada para utilizar o **ESP32-C6**, um chip moderno com suporte a Wi-Fi 6, exigindo adaptações específicas de pinagem para evitar conflitos com interfaces nativas.

### 2.1 Componentes Principais

| Componente | Função Técnica | Justificativa de Escolha |
| :--- | :--- | :--- |
| **ESP32-C6 Dev Module** | Processador e Wi-Fi | Arquitetura RISC-V moderna, baixo consumo e interface USB nativa. |
| **Servo Motor (SG90)** | Atuador de Dispensa | Controle preciso de posição angular para o mecanismo de comporta. |
| **Sensor DHT11** | Monitoramento Ambiental | Leitura de Temperatura e Umidade para garantir a qualidade do armazenamento da ração. |
| **Simulação de Peso** | Protocolo de Dados | A lógica do sensor de peso (HX711) foi implementada no protocolo JSON, com valores simulados para validação da interface web e estrutura de dados. |

### 2.2 Pinagem Detalhada e Solução de Conflitos

Durante o desenvolvimento, identificou-se que os pinos tradicionais (como 12 e 13) no ESP32-C6 são utilizados para a comunicação USB/JTAG nativa. O uso desses pinos causava a queda da conexão serial e falhas de upload.

**Solução Adotada:** Mapeamento para pinos livres de funções de *bootstrapping*:

| Componente | Pino ESP32-C6 | Configuração |
| :--- | :--- | :--- |
| **Servo Motor (Sinal)** | **GPIO 2** | Saída PWM (Calibrada 500-2400us) |
| **Sensor DHT11 (Dados)** | **GPIO 4** | `INPUT_PULLUP` (Resistor interno ativado via software) |

---

## 3. Arquitetura de Software e Comunicação

O software foi desenvolvido em C++ (Arduino IDE), unificando a interface web (HTML/CSS/JS) e a lógica de controle em um único binário para maior estabilidade e facilidade de manutenção ("Single File Architecture").

### 3.1 Firmware Embarcado

O código opera em *loop* contínuo com verificação não-bloqueante, utilizando as seguintes tecnologias:

* **Sincronização de Tempo (NTP):** O sistema conecta-se ao servidor `pool.ntp.org` via UDP para obter a hora exata (Fuso UTC -3), permitindo agendamentos precisos.
* **Armazenamento Volátil:** Os agendamentos são armazenados em uma estrutura de dados (`struct`) na memória RAM, permitindo inserção e remoção dinâmica de até 10 horários.
* **Calibração do Atuador:** O tempo de abertura da comporta é calculado dinamicamente pela fórmula: $Tempo = Gramas \times 40ms$.

### 3.2 Interface Web e API REST

A interface visual (Front-end) comunica-se com o ESP32 (Back-end) através de requisições HTTP assíncronas (AJAX/Fetch API).

**Endpoints da API Implementados:**

* `GET /data`: Retorna JSON com Temperatura, Umidade, Hora atual (NTP) e Peso.
* `GET /get-schedules`: Retorna a lista de horários salvos na memória.
* `POST /add-schedule`: Recebe payload JSON `{time: "HH:MM", portion: 50}` para salvar novo horário.
* `POST /del-schedule`: Recebe o índice do horário para exclusão.
* `POST /dispense`: Aciona a dispensa manual imediata.

---

## 4. Mecanismo de Dispensa e Calibração

Para o controle físico da ração, foi implementada uma lógica de estados no Servo Motor para evitar consumo excessivo de energia e ruído ("zumbido") causado por esforço mecânico contínuo.

1.  **Estado Repouso:** O motor permanece desligado logicamente (`detach`) na posição mecânica de **80 graus** (Fechado).
2.  **Estado Ativo:** Ao acionar, o motor liga (`attach`), move-se para **20 graus** (Aberto).
3.  **Estado Espera:** O motor desliga o sinal momentaneamente enquanto a ração cai (baseado no cálculo de tempo/gramatura).
4.  **Estado Fechamento:** O motor religa, move-se para **80 graus** e desliga novamente.

Essa abordagem aumentou a vida útil do componente e a estabilidade do sistema elétrico, evitando quedas de tensão no ESP32.

---

## 5. Resultados Alcançados

O projeto obteve êxito em todos os requisitos funcionais críticos de Redes Sem Fio e Sistemas Embarcados.

1.  **Estabilidade da Conexão:** O ESP32-C6 manteve a conexão Wi-Fi estável na rede "Ludmila_2.4", servindo a página web e respondendo a comandos com latência imperceptível.
2.  **Precisão Temporal:** A integração com NTP funcionou perfeitamente, acionando o motor no segundo exato (`00s`) do minuto agendado.
3.  **Integridade de Dados:** O protocolo JSON demonstrou ser eficaz para transportar tanto dados de sensores (leitura) quanto comandos de configuração complexos (escrita de agendamentos).
4.  **Resolução de Hardware:** A identificação correta dos pinos GPIO 2 e 4 solucionou os problemas iniciais de conectividade USB, permitindo o monitoramento serial simultâneo à operação Wi-Fi (via modo *USB CDC On Boot*).

---

## 6. Conclusão

O desenvolvimento do Smart Pet Feeder validou a capacidade do **ESP32-C6** como um nó de rede IoT robusto. O projeto demonstrou que, além de controlar hardware, o microcontrolador é capaz de gerenciar protocolos de rede complexos (HTTP, NTP, TCP/UDP) simultaneamente. A solução final oferece uma interface amigável, responsiva e um controle preciso, servindo como uma base sólida para produtos comerciais de automação residencial baseados em redes sem fio.

---

## 7. Referências

[1] ESP32-C6 Series Datasheet. *Espressif Systems*.
[2] Mills, D. L. Network Time Protocol (Version 3). *RFC 1305*.
[3] Biblioteca DHT Sensor Library e ESP32Servo. *Arduino Libraries Repository*.