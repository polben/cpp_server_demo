import { vector2 } from "../data/vector2.js";
export var InputTarget;
(function (InputTarget) {
    // haptic inputs
    InputTarget[InputTarget["MOUSE_POSITION"] = 0] = "MOUSE_POSITION";
    // button inputs
    // mouse
    InputTarget[InputTarget["LEFT"] = 1] = "LEFT";
    InputTarget[InputTarget["MIDDLE"] = 2] = "MIDDLE";
    InputTarget[InputTarget["RIGHT"] = 3] = "RIGHT";
    // control
    InputTarget[InputTarget["LSHIFT"] = 4] = "LSHIFT";
    // keyboard
    InputTarget[InputTarget["W"] = 5] = "W";
    InputTarget[InputTarget["A"] = 6] = "A";
    InputTarget[InputTarget["S"] = 7] = "S";
    InputTarget[InputTarget["D"] = 8] = "D";
})(InputTarget || (InputTarget = {}));
export class InputData {
    timestamp;
    constructor() {
        this.timestamp = performance.now();
    }
}
export class ButtonInputData extends InputData {
    pressed;
    constructor(pressed) {
        super();
        this.pressed = pressed;
    }
}
export class PointerInputData extends InputData {
    position;
    constructor(position) {
        super();
        this.position = position;
    }
}
export class InputHistory {
    inputQueue = [];
    queueSize;
    constructor(queueSize = 20) {
        this.queueSize = queueSize;
    }
    update(inputData) {
        this.inputQueue.push(inputData);
        if (this.inputQueue.length > this.queueSize) {
            this.inputQueue.splice(0, this.inputQueue.length - this.queueSize);
        }
    }
    getSize() {
        return this.inputQueue.length;
    }
    getLastEvent() {
        if (this.getSize() <= 0) {
            return undefined;
        }
        return this.inputQueue[this.getSize() - 1];
    }
    get events() {
        return this.inputQueue;
    }
}
export class InputState {
    inputMap = new Map();
    canvas;
    constructor(canvas) {
        this.canvas = canvas;
        this.inputMap.set(InputTarget.MOUSE_POSITION, new InputHistory());
        this.inputMap.set(InputTarget.LEFT, new InputHistory());
        this.inputMap.set(InputTarget.RIGHT, new InputHistory());
        this.inputMap.set(InputTarget.MIDDLE, new InputHistory());
        this.inputMap.set(InputTarget.LSHIFT, new InputHistory());
        this.inputMap.set(InputTarget.W, new InputHistory());
        this.inputMap.set(InputTarget.A, new InputHistory());
        this.inputMap.set(InputTarget.S, new InputHistory());
        this.inputMap.set(InputTarget.D, new InputHistory());
    }
    getHistory(inputTarget) {
        let history = this.inputMap.get(inputTarget);
        if (history === undefined) {
            console.warn("unknown key: " + inputTarget);
        }
        return history;
    }
    storeEvent(event) {
        const target = this.getInputTarget(event);
        if (target === null)
            return;
        // Mouse position
        if (target === InputTarget.MOUSE_POSITION && event instanceof MouseEvent) {
            const rect = this.canvas.getBoundingClientRect();
            const position = new vector2(event.clientX - rect.left, event.clientY - rect.top);
            let history = this.inputMap.get(target);
            if (history === undefined) {
                console.log("no history for" + target);
            }
            else {
                history.update(new PointerInputData(position));
            }
            return;
        }
        // Button events
        if (event instanceof MouseEvent || event instanceof KeyboardEvent) {
            console.log("button event: " + event);
            if (event.type === "mousedown" || event.type === "keydown") {
                this.inputMap.get(target)?.update(new ButtonInputData(true));
            }
            if (event.type === "mouseup" || event.type === "keyup") {
                this.inputMap.get(target)?.update(new ButtonInputData(false));
            }
        }
    }
    getInputTarget(event) {
        if (event instanceof WheelEvent) {
            return null;
        }
        if (event instanceof MouseEvent) {
            switch (event.type) {
                case "mousemove":
                    return InputTarget.MOUSE_POSITION;
                case "mousedown":
                case "mouseup":
                    switch (event.button) {
                        case 0: return InputTarget.LEFT;
                        case 1: return InputTarget.MIDDLE;
                        case 2: return InputTarget.RIGHT;
                    }
                    break;
            }
        }
        if (event instanceof KeyboardEvent) {
            switch (event.code) {
                case "ShiftLeft": return InputTarget.LSHIFT;
                case "KeyW": return InputTarget.W;
                case "KeyA": return InputTarget.A;
                case "KeyS": return InputTarget.S;
                case "KeyD": return InputTarget.D;
            }
        }
        return null;
    }
}
//# sourceMappingURL=input_state.js.map