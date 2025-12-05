document.addEventListener('DOMContentLoaded', () => {
    const weightData = document.getElementById('weight-data');
    const tempData = document.getElementById('temp-data');
    const humidityData = document.getElementById('humidity-data');
    const timeData = document.getElementById('time-data');
    const manualDispenseBtn = document.getElementById('manual-dispense');
    const scheduleTableBody = document.querySelector('#schedule-table tbody');
    const addScheduleForm = document.getElementById('add-schedule-form');

    async function fetchSensorData() {
        try {
            const response = await fetch('/data');
            if(response.ok) {
                const data = await response.json();
                tempData.textContent = data.temperature;
                humidityData.textContent = data.humidity;
                timeData.textContent = data.time; 
                weightData.textContent = "500.00"; // Simulado
            }
        } catch (error) { console.error(error); }
    }

    async function loadSchedules() {
        try {
            const response = await fetch('/get-schedules');
            const schedules = await response.json();
            renderSchedule(schedules);
        } catch (error) { console.error(error); }
    }

    function renderSchedule(schedules) {
        scheduleTableBody.innerHTML = '';
        schedules.forEach((schedule, index) => {
            const row = scheduleTableBody.insertRow();
            const horaF = ('0' + schedule.h).slice(-2);
            const minF = ('0' + schedule.m).slice(-2);
            row.insertCell().textContent = `${horaF}:${minF}`;
            row.insertCell().textContent = schedule.p;
            const statusCell = row.insertCell();
            statusCell.textContent = 'Ativo';
            statusCell.className = 'status-active';
            const actionCell = row.insertCell();
            const deleteBtn = document.createElement('button');
            deleteBtn.textContent = 'Excluir';
            deleteBtn.className = 'delete-btn';
            deleteBtn.onclick = () => deleteSchedule(index);
            actionCell.appendChild(deleteBtn);
        });
    }

    addScheduleForm.addEventListener('submit', (e) => {
        e.preventDefault();
        const time = document.getElementById('new-time').value;
        const portion = document.getElementById('new-portion').value;
        if (time && portion) {
            fetch('/add-schedule', {
                method: 'POST',
                headers: {'Content-Type': 'application/json'},
                body: JSON.stringify({ time: time, portion: portion })
            }).then(r => {
                if(r.ok) { 
                    loadSchedules(); 
                    addScheduleForm.reset();
                    alert("Agendamento salvo!");
                } else alert("Erro!");
            });
        }
    });

    function deleteSchedule(index) {
        if(!confirm("Excluir?")) return;
        fetch('/del-schedule', {
            method: 'POST',
            headers: {'Content-Type': 'application/json'},
            body: JSON.stringify({ index: index })
        }).then(() => loadSchedules());
    }

    manualDispenseBtn.addEventListener('click', () => {
        if(!confirm("Dispensar 50g agora?")) return;
        fetch('/dispense', {
            method: 'POST',
            body: JSON.stringify({ portion: 50 })
        }).then(() => alert("Comando enviado!"));
    });

    fetchSensorData();
    loadSchedules();
    setInterval(fetchSensorData, 1000); 
});