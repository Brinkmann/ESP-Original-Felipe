const settingsPage = document.getElementById("settings-page");
const patternsPage = document.getElementById("patterns-page");

settingsPage.style.display = "none";
const tableContainer = document.getElementById("table-container");
const table = document.createElement("table");
let activePattern = null;

document
  .getElementById("patterns-btn")
  .addEventListener("click", onPatternsPressed);
document
  .getElementById("settings-btn")
  .addEventListener("click", onSettingsPressed);

function createCell(text) {
  const cell = document.createElement("td");
  cell.textContent = text;
  return cell;
}

function handleSliderToggleChange(slider, rowNumber) {
  const isChecked = slider.checked;
  if (isChecked) {
    if (activePattern !== null && activePattern !== rowNumber) {
      const previousActiveSlider = document.getElementById(
        `pattern${activePattern}`
      );
      previousActiveSlider.checked = false;
    }
    activePattern = rowNumber;
    console.log(`Pattern ${rowNumber} is ON`);
  } else {
    activePattern = null;
    console.log(`Pattern ${rowNumber} is OFF`);
  }
  const data = {
    pattern: rowNumber,
    state: isChecked,
  };
  fetch("/patterns", {
    method: "POST",
    headers: {
      "Content-Type": "application/json",
    },
    body: JSON.stringify(data),
  })
    .then((response) => response.text())
    .then((message) => {
      console.log(message);
    })
    .catch((error) => {
      console.error("Error:", error);
    });
}
function createSliderToggleSwitch(rowNumber) {
  const slider = document.createElement("input");
  slider.type = "checkbox";
  slider.className = "slider-toggle";
  slider.id = `pattern${rowNumber}`; // Set a unique ID for each slider
  // Attach the click event listener to handle the pattern change
  slider.addEventListener("click", () =>
    handleSliderToggleChange(slider, rowNumber)
  );
  return slider;
}

function createRow(rowNumber) {
  const row = document.createElement("tr");
  row.appendChild(createCell("Pattern " + rowNumber));
  const cell = createCell("");
  cell.appendChild(createSliderToggleSwitch(rowNumber));
  row.appendChild(cell);
  return row;
}

function createPatternsTable() {
  const numberOfPatternsDefault = 8;
  table.style.width = "100%";

  table.classList.add("patterns-page");

  for (let i = 1; i <= numberOfPatternsDefault; i++) {
    const newRow = createRow(i);
    table.appendChild(newRow);
  }

  const tableContainer = document.getElementById("table-container");
  tableContainer.appendChild(table);
}

function initIndexPage() {
  console.log("Loading page initially.");
  createPatternsTable();
}

function onPatternsPressed() {
  settingsPage.style.display = "none";
  patternsPage.style.display = "block";
  console.log("Show Patterns Page :) ");
}

function onSettingsPressed() {
  settingsPage.style.display = "block";
  patternsPage.style.display = "none";
  console.log("Show Settings Page :) ");
}

initIndexPage();
