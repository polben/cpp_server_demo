export class MouseInput {

    constructor(canvas) {

        this.canvas = canvas;

        // Current mouse state
        this.current = {

            position: { x: 0, y: 0 },

            left: false,
            middle: false,
            right: false,

            wheel: 0

        };


        // Previous mouse state
        this.previous = {

            position: { x: 0, y: 0 },

            left: false,
            middle: false,
            right: false

        };


        // Derived mouse state
        this.state = {

            delta: { x: 0, y: 0 },

            deltaTime: 0,

            left: {
                down: false,
                pressed: false,
                released: false,
                held: false
            },

            middle: {
                down: false,
                pressed: false,
                released: false,
                held: false
            },

            right: {
                down: false,
                pressed: false,
                released: false,
                held: false
            },

            wheelDelta: 0

        };


        this.lastFrameTime = 0;

        this.init();

    }


    // Collect browser events
    init() {

        // Mouse movement
        this.canvas.addEventListener("mousemove", (event) => {

            const rect = this.canvas.getBoundingClientRect();

            this.current.position.x = event.clientX - rect.left;
            this.current.position.y = event.clientY - rect.top;

        });


        // Mouse buttons pressed
        this.canvas.addEventListener("mousedown", (event) => {

            if (event.button === 0) this.current.left = true;
            if (event.button === 1) this.current.middle = true;
            if (event.button === 2) this.current.right = true;

        });


        // Mouse buttons released
        window.addEventListener("mouseup", (event) => {

            if (event.button === 0) this.current.left = false;
            if (event.button === 1) this.current.middle = false;
            if (event.button === 2) this.current.right = false;

        });


        // Mouse wheel
        this.canvas.addEventListener("wheel", (event) => {

            this.current.wheel += event.deltaY;

        });


        // Prevent browser context menu
        this.canvas.addEventListener("contextmenu", (event) => {

            event.preventDefault();

        });

    }


    // Process mouse state
    update(time) {

        // Delta time
        if (this.lastFrameTime === 0) {
            this.lastFrameTime = time;
        }

        this.state.deltaTime = (time - this.lastFrameTime) / 1000;

        this.lastFrameTime = time;


        // Mouse movement delta
        this.state.delta.x =
            this.current.position.x - this.previous.position.x;

        this.state.delta.y =
            this.current.position.y - this.previous.position.y;


        // Process button states
        const buttons = ["left", "middle", "right"];

        for (const name of buttons) {

            const current = this.current[name];
            const previous = this.previous[name];

            this.state[name].down = current;

            this.state[name].pressed = current && !previous;

            this.state[name].released = !current && previous;

            this.state[name].held = current && previous;

        }


        // Mouse wheel delta
        this.state.wheelDelta = this.current.wheel;

        this.current.wheel = 0;


        // Save current state for next frame
        this.previous.position.x = this.current.position.x;
        this.previous.position.y = this.current.position.y;

        this.previous.left = this.current.left;
        this.previous.middle = this.current.middle;
        this.previous.right = this.current.right;

    }


    // Button queries
    isDown(button) {
        return this.state[button]?.down ?? false;
    }

    isPressed(button) {
        return this.state[button]?.pressed ?? false;
    }

    isReleased(button) {
        return this.state[button]?.released ?? false;
    }

    isHeld(button) {
        return this.state[button]?.held ?? false;
    }


    // Time-scaled mouse movement
    get deltaTimeScaled() {

        const referenceFrameTime = 1 / 60;

        const scale = referenceFrameTime /
            Math.max(this.state.deltaTime, 0.000001);

        return {
            x: this.state.delta.x * scale,
            y: this.state.delta.y * scale
        };

    }

}
