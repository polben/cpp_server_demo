import { vector2 } from "../data/vector2.js";
import { InputState, InputTarget, PointerInputData } from "./input_state.js";
export class InputHandler {
    // declarations
    canvas;
    inputState;
    constructor(canvas) {
        this.canvas = canvas;
        this.inputState = new InputState(canvas);
        this.addEventListeners();
    }
    // public
    getMousePosition() {
        const mouseMoveHistory = this.inputState.getHistory(InputTarget.MOUSE_POSITION);
        if (mouseMoveHistory === undefined) {
            return new vector2(0, 0);
        }
        if (mouseMoveHistory.events.length <= 0) {
            return new vector2(0, 0);
        }
        const mouseData = mouseMoveHistory.events[mouseMoveHistory.events.length - 1];
        if (!(mouseData instanceof PointerInputData)) {
            console.warn("Mouse data is not PointerInputData!");
            return new vector2(0, 0);
        }
        return mouseData.position;
    }
    isReleased(button) {
        let history = this.inputState.getHistory(button);
        if (history === undefined || history.getSize() === 0) {
            return false;
        }
        let lastEvent = history.getLastEvent();
        if (lastEvent === undefined) {
            console.log("button history contains non-button data");
            return false;
        }
        let now = performance.now();
        return !lastEvent.pressed;
    }
    // private
    addEventListeners() {
        const mouseEvents = [
            "mousemove",
            "mousedown",
            "mouseup",
            "wheel"
        ];
        const keyboardEvents = [
            "keydown",
            "keyup"
        ];
        for (const eventType of mouseEvents) {
            this.canvas.addEventListener(eventType, (event) => {
                this.inputState.storeEvent(event);
            });
        }
        for (const eventType of keyboardEvents) {
            window.addEventListener(eventType, (event) => {
                this.inputState.storeEvent(event);
            });
        }
    }
}
//# sourceMappingURL=input_handler.js.map