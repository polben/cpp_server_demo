document.addEventListener("DOMContentLoaded", () => {

console.log("App.js successfully loaded!");

// Display a welcome message.
const heading = document.querySelector("h1");

if (heading) {
    heading.addEventListener("click", () => {
        alert("Hello from JavaScript!");
    });

    heading.style.cursor = "pointer";
    heading.title = "Click me!";
}

// Add a live clock.
const clock = document.createElement("p");
clock.id = "clock";

document.body.appendChild(clock);

function updateClock() {
    clock.textContent = `Server page loaded at: ${new Date().toLocaleTimeString()}`;
}

updateClock();
setInterval(updateClock, 1000);

// Test communication with the C++ server.
async function testServer() {
    try {
        const response = await fetch("/api/health");

        if (!response.ok) {
            throw new Error(`HTTP error: ${response.status}`);
        }

        const data = await response.text();

        console.log("Server response:", data);

    } catch (error) {
        console.log("API endpoint not available yet:", error.message);
    }
}

testServer();


});