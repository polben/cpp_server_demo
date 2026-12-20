import { vector2 } from "../data/vector2.js";
import { ButtonInputData, InputData, InputHistory, InputState, InputTarget, PointerInputData } from "./input_state.js";



export class InputHandler {
// declarations
    canvas: HTMLCanvasElement;

    private inputState: InputState;

    constructor (canvas: HTMLCanvasElement) {
        this.canvas = canvas;
        this.inputState = new InputState(canvas);


        this.addEventListeners();
    }


// public
    public getMousePosition(): vector2 {
        const mouseMoveHistory = this.inputState.getHistory(InputTarget.MOUSE_POSITION);

        if (mouseMoveHistory === undefined) {
            return new vector2(0, 0);
        }

        if (mouseMoveHistory.events.length <= 0) {
            return new vector2(0,0);
        }

        const mouseData = mouseMoveHistory.events[mouseMoveHistory.events.length - 1];

        if (!(mouseData instanceof PointerInputData)) {
            console.warn("Mouse data is not PointerInputData!");
            return new vector2(0, 0);
        }

        return mouseData.position;
    }

    public isReleased(button: InputTarget) : boolean {
        let history: InputHistory | undefined = this.inputState.getHistory(button);

        if (history === undefined || history.getSize() === 0) {
            return false;
        }

        let lastEvent : ButtonInputData | undefined = history.getLastEvent() as ButtonInputData;

        if (lastEvent === undefined) {
            console.log("button history contains non-button data");
            return false;
        }

        let now : number = performance.now();

        return !lastEvent.pressed;

    }


// private

    private addEventListeners(): void {

        const mouseEvents = [
            "mousemove",
            "mousedown",
            "mouseup",
            "wheel"
        ] as const;

        const keyboardEvents = [
            "keydown",
            "keyup"
        ] as const;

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