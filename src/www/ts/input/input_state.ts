import { vector2 } from "../data/vector2.js";

export enum InputTarget {

    // haptic inputs
    MOUSE_POSITION,

    // button inputs
    // mouse
    LEFT,
    MIDDLE,
    RIGHT,

    // control
    LSHIFT,
    
    // keyboard
    W, A, S, D
}

export abstract class InputData {
    timestamp: number;

    constructor () {
        this.timestamp = performance.now();
    }

}

export class ButtonInputData extends InputData {

    pressed: boolean;

    constructor(pressed: boolean) {
        super();

        this.pressed = pressed;

    }

}

export class PointerInputData extends InputData {
    position: vector2;

    constructor (position: vector2) {
        super();

        this.position = position;
    }
}

export class InputHistory {

    public inputQueue: InputData[] = [];
    private queueSize: number;

    constructor (queueSize: number = 20) {
        this.queueSize = queueSize;

    }

    public update(inputData: InputData): void {

        this.inputQueue.push(inputData);


        if (this.inputQueue.length > this.queueSize) {
            this.inputQueue.splice(0, this.inputQueue.length - this.queueSize);
        }

    }

    public getSize() : number {
        return this.inputQueue.length;
    }

    public getLastEvent() : InputData | undefined {
        if (this.getSize() <= 0) {
            return undefined;
        }

        return this.inputQueue[this.getSize() - 1];
    }

    public get events(): readonly InputData[] {
        return this.inputQueue;
    }


}

export class InputState {

    public inputMap: Map<InputTarget, InputHistory> = new Map<InputTarget, InputHistory>();
    private canvas: HTMLCanvasElement;

    constructor (canvas: HTMLCanvasElement) {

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

    public getHistory(inputTarget: InputTarget) : InputHistory | undefined {
        let history = this.inputMap.get(inputTarget);

        if(history === undefined) {
            console.warn("unknown key: " + inputTarget);
        }

        return history;
    }

    public storeEvent(event: MouseEvent | WheelEvent | KeyboardEvent): void {

        const target = this.getInputTarget(event);

        if (target === null) return;

        // Mouse position
        if (target === InputTarget.MOUSE_POSITION && event instanceof MouseEvent) {

            const rect = this.canvas.getBoundingClientRect();

            const position = new vector2(
                event.clientX - rect.left,
                event.clientY - rect.top
            );

            let history = this.inputMap.get(target);

            if (history === undefined) {
                console.log("no history for" + target);
            } else {
                history.update(new PointerInputData(position));
            }

            return;
        }

        // Button events
        if (event instanceof MouseEvent || event instanceof KeyboardEvent) {

            console.log("button event: " + event);

            if (event.type === "mousedown" || event.type === "keydown") {

                this.inputMap.get(target)?.update(
                    new ButtonInputData(true)
                );

            }

            if (event.type === "mouseup" || event.type === "keyup") {

                this.inputMap.get(target)?.update(
                    new ButtonInputData(false)
                );

            }

        }

    }

    private getInputTarget(event: MouseEvent | WheelEvent | KeyboardEvent): InputTarget | null {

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