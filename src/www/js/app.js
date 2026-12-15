document.addEventListener("DOMContentLoaded", () => {

    console.log("CppServer frontend successfully loaded!");

    // =====================================
    // LIVE CLOCK
    // =====================================

    const clock = document.querySelectorAll("#clock");

    function updateClock() {

        const currentTime = new Date();

        const formattedTime = currentTime.toLocaleTimeString();

        clock.forEach(element => {
            element.textContent = `Local time: ${formattedTime}`;
        });

    }

    updateClock();

    setInterval(updateClock, 1000);


    // =====================================
    // WELCOME BUTTON
    // =====================================

    const helloButton = document.querySelector("#helloButton");

    if (helloButton) {

        helloButton.addEventListener("click", () => {

            alert("Hello from your C++ powered website!");

            console.log("Welcome button clicked!");

        });

    }


    // =====================================
    // INTERACTIVE COUNTER
    // =====================================

    const counterDisplay = document.querySelector("#counter");

    const increaseButton = document.querySelector("#increaseButton");

    const decreaseButton = document.querySelector("#decreaseButton");

    const resetButton = document.querySelector("#resetButton");


    if (
        counterDisplay &&
        increaseButton &&
        decreaseButton &&
        resetButton
    ) {

        let counter = 0;

        function updateCounter() {

            counterDisplay.textContent = counter;

        }

        increaseButton.addEventListener("click", () => {

            counter++;

            updateCounter();

        });


        decreaseButton.addEventListener("click", () => {

            counter--;

            updateCounter();

        });


        resetButton.addEventListener("click", () => {

            counter = 0;

            updateCounter();

        });

    }


    // =====================================
    // RANDOM MESSAGE GENERATOR
    // =====================================

    const messageButton = document.querySelector("#messageButton");

    const messageOutput = document.querySelector("#messageOutput");


    if (messageButton && messageOutput) {

        const messages = [

            "C++ is incredibly powerful!",

            "Every expert was once a beginner.",

            "Your server is serving this page right now!",

            "Boost.Asio makes asynchronous networking possible.",

            "Keep experimenting and learning!",

            "Behind every website is a lot of interesting code.",

            "You just made a button work with JavaScript!"

        ];


        messageButton.addEventListener("click", () => {

            const randomIndex = Math.floor(
                Math.random() * messages.length
            );

            messageOutput.textContent = messages[randomIndex];

        });

    }


    // =====================================
    // NAVIGATION DEBUGGING
    // =====================================

    const navigationLinks = document.querySelectorAll(".navbar nav a");

    navigationLinks.forEach(link => {

        link.addEventListener("click", () => {

            console.log(`Navigating to: ${link.getAttribute("href")}`);

        });

    });


    // =====================================
    // PAGE INFORMATION
    // =====================================

    console.log("Current page:", window.location.pathname);

    console.log("JavaScript initialization complete!");

});
