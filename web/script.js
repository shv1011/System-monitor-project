async function fetchStats() {
    const res = await fetch("/stats");
    const data = await res.json();

    update("cpu", data.cpu, "cpuBar");
    update("memory", data.memory, "memBar");
    update("disk", data.disk, "diskBar");
}

function update(id, value, barId) {
    document.getElementById(id).innerText = value;

    let num = parseInt(value) || 0;
    document.getElementById(barId).style.width = num + "%";
}

setInterval(fetchStats, 1000);
fetchStats();