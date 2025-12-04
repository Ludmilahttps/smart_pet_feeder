_# Smart Pet Feeder (Alimentador Automático Inteligente para Gatos)

## Visão Geral

Este projeto consiste no desenvolvimento de um **Alimentador Automático Inteligente para Gatos (Smart Pet Feeder)**, utilizando o microcontrolador **ESP32** como unidade central. O sistema integra múltiplos sensores e atuadores para automatizar e monitorar a alimentação, sendo totalmente controlado e configurável por uma **interface web** hospedada no próprio dispositivo.

O projeto foi desenvolvido para a disciplina de **Redes Sem Fio** (UFSC), com foco na integração de hardware, software embarcado, comunicação de rede (Wi-Fi) e interface de usuário via Web Server.

---

## Estrutura do Repositório

| Diretório | Conteúdo | Descrição |
| :--- | :--- | :--- |
| `src/firmware` | Código Arduino (`.ino`) | Contém o código-fonte principal que roda no ESP32, responsável pela lógica de agendamento, controle do motor e leitura dos sensores. |
| `src/web_interface` | HTML, CSS, JavaScript | Arquivos estáticos da interface web que será servida pelo ESP32. Permite a configuração de agendamentos e o monitoramento em tempo real. |
| `docs` | Documentação (`.md`) | Contém toda a documentação do projeto, incluindo o relatório detalhado, especificações de hardware e software. |
| `docs/assets` | Imagens e Diagramas | Local para armazenar diagramas de circuito, fotos do protótipo e outros recursos visuais. |
| `LICENSE` | Licença MIT | Define os termos de uso e distribuição do código. |

---

## 1. Componentes de Hardware

O sistema integra os seguintes componentes para automação e monitoramento:

| Componente | Função no Projeto |
| :--- | :--- |
| **Placa ESP32** | Microcontrolador, servidor web e conectividade Wi-Fi. |
| **Servo Motor** | Atuador para dispensar o alimento no momento programado. |
| **Célula de Carga + HX711** | Sensor de peso para monitorar o nível de ração restante e a quantidade dispensada. |
| **Sensor DHT11** | Monitoramento da temperatura e umidade ambiente. |

---

## 2. Funcionalidades Chave

O projeto implementa as seguintes funcionalidades, controladas via Web Server:

1.  **Agendamento de Alimentação:** Configuração de múltiplos horários e quantidades de porção via interface web, sincronizados via NTP.
2.  **Dispensa de Porção:** Acionamento preciso do Servo Motor para liberar a quantidade de alimento desejada.
3.  **Monitoramento de Estoque:** Leitura em tempo real do peso da ração restante, com alerta de nível baixo.
4.  **Monitoramento Ambiental:** Exibição da temperatura e umidade ambiente.
5.  **Alimentação Manual:** Opção de dispensar uma porção imediatamente via botão na interface web.

---

## 3. Documentação

A documentação completa do projeto, que serve como relatório final, pode ser encontrada na pasta `docs/`.

- **[Relatório Detalhado](docs/Relatorio_Pre_Projeto.md)**: Detalhamento do escopo, componentes, arquitetura de software e cronograma do projeto.

---

## 4. Código de Exemplo (Protótipo - `src/firmware/main.ino`)

O código de exemplo demonstra a inicialização dos componentes e a estrutura básica do Web Server.

**(O código de exemplo completo será adicionado na Fase 4)**

---

## 5. Autorias

*   **[Ludmila Silveira]**
