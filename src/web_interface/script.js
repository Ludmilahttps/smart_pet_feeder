_document.addEventListener('DOMContentLoaded', () => {
    const weightData = document.getElementById('weight-data');
    const tempData = document.getElementById('temp-data');
    const humidityData = document.getElementById('humidity-data');
    const timeData = document.getElementById('time-data');
    const manualDispenseBtn = document.getElementById('manual-dispense');
    const scheduleTableBody = document.querySelector('#schedule-table tbody');
    const addScheduleForm = document.getElementById('add-schedule-form');

    // Estado inicial de agendamentos
    let schedules = [
        { id: 1, time: "08:00", portion: 50, enabled: true },
        { id: 2, time: "12:30", portion: 40, enabled: true },
        { id: 3, time: "18:00", portion: 60, enabled: true }
    ];

    // Função para buscar dados do ESP32 (simulado)
    async function fetchSensorData() {
        try {
            // Simulação de dados
            const data = {
                weight: (Math.random() * 1000 + 500).toFixed(2), // 500g a 1500g
                temperature: (Math.random() * 5 + 25).toFixed(1), // 25C a 30C
                humidity: (Math.random() * 10 + 60).toFixed(1), // 60% a 70%
                time: new Date().toLocaleTimeString('pt-BR')
            };

            weightData.textContent = data.weight;
            tempData.textContent = data.temperature;
            humidityData.textContent = data.humidity;
            timeData.textContent = data.time;

        } catch (error) {
            console.error("Erro ao buscar dados do sensor:", error);
            weightData.textContent = "Erro";
        }
    }

    // Função para enviar comando de dispensa
    async function sendDispenseCommand(portion) {
        try {
            console.log(`Comando de dispensa de ${portion}g enviado.`);
            alert(`Dispensa de ${portion}g solicitada!`);
        } catch (error) {
            console.error("Erro ao enviar comando de dispensa:", error);
            alert("Erro ao solicitar dispensa.");
        }
    }

    // Função para renderizar a tabela de agendamentos
    function renderSchedule() {
        scheduleTableBody.innerHTML = '';
        schedules.forEach(schedule => {
            const row = scheduleTableBody.insertRow();
            
            row.insertCell().textContent = schedule.time;
            row.insertCell().textContent = schedule.portion;
            
            const statusCell = row.insertCell();
            statusCell.textContent = schedule.enabled ? 'Ativo' : 'Inativo';
            statusCell.className = schedule.enabled ? 'status-active' : 'status-inactive';

            const actionCell = row.insertCell();
            const deleteBtn = document.createElement('button');
            deleteBtn.textContent = 'Excluir';
            deleteBtn.className = 'delete-btn';
            deleteBtn.onclick = () => deleteSchedule(schedule.id);
            actionCell.appendChild(deleteBtn);
        });
    }

    // Função para adicionar agendamento
    addScheduleForm.addEventListener('submit', (e) => {
        e.preventDefault();
        const time = document.getElementById('new-time').value;
        const portion = parseInt(document.getElementById('new-portion').value);

        if (time && portion) {
            const newId = schedules.length ? Math.max(...schedules.map(s => s.id)) + 1 : 1;
            schedules.push({ id: newId, time: time, portion: portion, enabled: true });
            renderSchedule();
            addScheduleForm.reset();
            //! enviar o agendamento pro esp
            console.log("Novo agendamento adicionado:", time, portion);
        }
    });

    // Função para excluir agendamento
    function deleteSchedule(id) {
        schedules = schedules.filter(s => s.id !== id);
        renderSchedule();
        //! enviar comando de exclusão para o ESP32
        console.log("Agendamento excluído:", id);
    }

    // Evento para dispensa manual
    manualDispenseBtn.addEventListener('click', () => {
        sendDispenseCommand(50);
    });

    // Inicialização
    fetchSensorData();
    setInterval(fetchSensorData, 5000);
    renderSchedule();
});
