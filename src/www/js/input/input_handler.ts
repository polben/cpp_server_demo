import { vector2 } from "../data/vector2";
import { InputState, InputTarget, PointerInputData } from "./input_state";



export class Input {
// declarations
    canvas: HTMLCanvasElement;

    private inputState: InputState;

    constructor (canvas: HTMLCanvasElement) {
        this.canvas = canvas;
        this.inputState = new InputState(canvas);

        this.addEventListeners();
    }


// private

    private addEventListeners(): void {
        const mouseEvents = [
            "mousemove",
            "mousedown",
            "mouseup",
            "wheel",
            "keydown",
            "keyup"
        ] as const;

        for (const eventType of mouseEvents) {

            this.canvas.addEventListener(eventType, (event) => {
                this.inputState.update(event);
            });

        }
    }
}