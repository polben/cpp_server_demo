import * as THREE from "three";

export class CanvasEditor {
    
    private canvas: HTMLCanvasElement;
    private viewport: HTMLElement;


    private renderer: THREE.WebGLRenderer;

    constructor () {
        const canvas = document.getElementById("myCanvas");
        const viewport = document.getElementById("viewport");

        if (!(canvas instanceof HTMLCanvasElement)) {
            throw new Error("Canvas element not found!");
        }

        if (!(viewport instanceof HTMLElement)) {
            throw new Error("Viewport element not found!");
        }

        this.canvas = canvas;
        this.viewport = viewport;


    }
}