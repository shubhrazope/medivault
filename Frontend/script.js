// =====================================
// MEDIVAULT - JAVASCRIPT
// =====================================

// Backend address
const API = "http://localhost:8080";

// Show a small message on the screen
function showMessage(message) {
  const toast = document.getElementById("toast");

  toast.innerText = message;
  toast.classList.add("show");

  setTimeout(function () {
    toast.classList.remove("show");
  }, 2500);
}

// =====================================
// LOAD SENSOR DATA
// =====================================

async function loadSensors() {
  const response = await fetch(API + "/api/sensors");

  const data = await response.json();

  // Show temperature
  document.getElementById("temperatureValue").innerText =
    data.temperature + " °C";

  document.getElementById("sensorTemperature").innerText =
    data.temperature + " °C";

  // Show humidity
  document.getElementById("humidityValue").innerText = data.humidity + " %";

  document.getElementById("sensorHumidity").innerText = data.humidity + " %";

  // Show door status
  document.getElementById("doorStatus").innerText = data.doorStatus;

  // Show lock status
  document.getElementById("lockStatus").innerText = data.lockStatus;

  // Update temperature progress bar
  let temperatureWidth = (data.temperature / 40) * 100;

  document.getElementById("temperatureProgress").style.width =
    Math.max(0, Math.min(100, temperatureWidth)) + "%";

  // Update humidity progress bar
  let humidityWidth = data.humidity;

  document.getElementById("humidityProgress").style.width =
    Math.max(0, Math.min(100, humidityWidth)) + "%";
}

// =====================================
// LOAD MEDICINES
// =====================================

async function loadMedicines() {
  const response = await fetch(API + "/api/medicines");

  const medicines = await response.json();

  const table = document.getElementById("medicineTable");

  table.innerHTML = "";

  document.getElementById("medicineCount").innerText = medicines.length;

  document.getElementById("inventoryCount").innerText =
    medicines.length + " medicines";

  // Show a message if inventory is empty
  if (medicines.length === 0) {
    table.innerHTML =
      '<tr><td colspan="5" class="empty-table">No medicines found.</td></tr>';

    return;
  }

  // Display each medicine
  medicines.forEach(function (medicine) {
    const row = document.createElement("tr");

    row.innerHTML = `
            <td>${medicine.id}</td>
            <td><strong>${medicine.name}</strong></td>
            <td>${medicine.quantity}</td>
            <td>${medicine.expiryDate}</td>

            <td>
                <button class="action-button edit-button"
                    onclick="editMedicine(${medicine.id})">
                    <i class="fa-solid fa-pen"></i>
                </button>

                <button class="action-button delete-button"
                    onclick="deleteMedicine(${medicine.id})">
                    <i class="fa-solid fa-trash"></i>
                </button>
            </td>
        `;

    table.appendChild(row);
  });
}

// =====================================
// ADD MEDICINE
// =====================================

document
  .getElementById("medicineForm")
  .addEventListener("submit", async function (event) {
    event.preventDefault();

    // Get values from the form
    const medicine = {
      id: Number(document.getElementById("medicineId").value),

      name: document.getElementById("medicineName").value,

      quantity: Number(document.getElementById("medicineQuantity").value),

      expiryDate: document.getElementById("medicineExpiry").value,
    };

    // Send medicine to Spring Boot
    const response = await fetch(API + "/api/medicines", {
      method: "POST",

      headers: {
        "Content-Type": "application/json",
      },

      body: JSON.stringify(medicine),
    });

    if (response.ok) {
      showMessage("Medicine added successfully!");

      document.getElementById("medicineForm").reset();

      loadMedicines();
    } else {
      showMessage("Could not add medicine.");
    }
  });

// =====================================
// DELETE MEDICINE
// =====================================

async function deleteMedicine(id) {
  const confirmDelete = confirm(
    "Are you sure you want to delete this medicine?",
  );

  if (confirmDelete) {
    const response = await fetch(API + "/api/medicines/" + id, {
      method: "DELETE",
    });

    if (response.ok) {
      showMessage("Medicine deleted successfully!");

      loadMedicines();
    } else {
      showMessage("Could not delete medicine.");
    }
  }
}

// =====================================
// EDIT MEDICINE
// =====================================

async function editMedicine(id) {
  // Get the new quantity
  const quantity = prompt("Enter the new medicine quantity:");

  if (quantity === null) {
    return;
  }

  if (
    quantity.trim() === "" ||
    Number(quantity) < 0 ||
    !Number.isInteger(Number(quantity))
  ) {
    showMessage("Please enter a valid quantity.");
    return;
  }

  // Get current medicine details
  const response = await fetch(API + "/api/medicines");

  const medicines = await response.json();

  const medicine = medicines.find(function (item) {
    return item.id === id;
  });

  if (medicine) {
    medicine.quantity = Number(quantity);

    // Send updated medicine to backend
    const updateResponse = await fetch(API + "/api/medicines/" + id, {
      method: "PUT",

      headers: {
        "Content-Type": "application/json",
      },

      body: JSON.stringify(medicine),
    });

    if (updateResponse.ok) {
      showMessage("Medicine quantity updated!");

      loadMedicines();
    } else {
      showMessage("Could not update medicine.");
    }
  }
}

// =====================================
// LOAD ALERTS
// =====================================

async function loadAlerts() {
  const response = await fetch(API + "/api/alerts");

  const alerts = await response.json();

  const alertList = document.getElementById("alertsList");

  alertList.innerHTML = "";

  // Update alert counts
  document.getElementById("alertCount").innerText = alerts.length;

  document.getElementById("alertBadge").innerText = alerts.length + " Alerts";

  // If there are no alerts
  if (alerts.length === 0) {
    alertList.innerHTML = `
            <div class="empty-state">
                <i class="fa-solid fa-circle-check"></i>
                <h3>All clear!</h3>
                <p>No active alerts detected.</p>
            </div>
        `;

    return;
  }

  // Display all alerts
  alerts.forEach(function (alert) {
    const alertItem = document.createElement("div");

    alertItem.className = "alert-item";

    alertItem.innerHTML = `
            <i class="fa-solid fa-triangle-exclamation"></i>
            <p>${alert}</p>
        `;

    alertList.appendChild(alertItem);
  });
}

// =====================================
// LOAD RFID ACCESS LOGS
// =====================================

async function loadAccessLogs() {
  const response = await fetch(API + "/api/access-logs");

  const logs = await response.json();

  const table = document.getElementById("accessTable");

  table.innerHTML = "";

  document.getElementById("accessCount").innerText = logs.length + " records";

  if (logs.length === 0) {
    table.innerHTML =
      '<tr><td colspan="3" class="empty-table">No access records found.</td></tr>';

    return;
  }

  // Display access records
  logs
    .slice()
    .reverse()
    .forEach(function (log) {
      const row = document.createElement("tr");

      let statusClass = "status-denied";

      if (log.accessStatus === "AUTHORIZED") {
        statusClass = "status-authorized";
      }

      row.innerHTML = `
            <td><strong>${log.uid}</strong></td>

            <td>
                <span class="status-badge ${statusClass}">
                    ${log.accessStatus}
                </span>
            </td>

            <td>${log.timestamp}</td>
        `;

      table.appendChild(row);
    });
}

// =====================================
// SIMULATE RFID SCAN
// =====================================

document
  .getElementById("rfidForm")
  .addEventListener("submit", async function (event) {
    event.preventDefault();

    const uid = document.getElementById("rfidUid").value;

    const response = await fetch(API + "/api/access-logs", {
      method: "POST",

      headers: {
        "Content-Type": "application/json",
      },

      body: JSON.stringify({
        uid: uid,
      }),
    });

    if (response.ok) {
      const result = await response.json();

      showMessage("Card access: " + result.accessStatus);

      document.getElementById("rfidForm").reset();

      loadAccessLogs();
    } else {
      showMessage("RFID scan failed.");
    }
  });

// =====================================
// LOAD COMPLETE DASHBOARD
// =====================================

async function loadDashboard() {
  const status = document.getElementById("connectionStatus");

  status.innerText = "Connecting...";

  try {
    await loadSensors();

    await loadMedicines();

    await loadAlerts();

    await loadAccessLogs();

    status.innerText = "Connected";
  } catch (error) {
    status.innerText = "Connection failed";

    showMessage("Cannot connect to backend. Check Spring Boot.");

    console.log(error);
  }
}

// =====================================
// START DASHBOARD
// =====================================

loadDashboard();

// Refresh dashboard every 5 seconds
setInterval(function () {
  loadDashboard();
}, 1000);
