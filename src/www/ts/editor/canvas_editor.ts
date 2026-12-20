import * as THREE from "three";

import { Camera } from "../rendering/camera.js";
import { InputHandler } from "../input/input_handler.js";
import { InputTarget } from "../input/input_state.js";

export class CanvasEditor {

    private canvas: HTMLCanvasElement;
    private viewport: HTMLElement;

    private renderer: THREE.WebGLRenderer;
    private scene: THREE.Scene;
    private camera: Camera;
    private inputHandler: InputHandler;

    constructor() {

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
        this.inputHandler = new InputHandler(canvas);

        this.renderer = new THREE.WebGLRenderer({
            canvas: this.canvas,
            antialias: true
        });

        this.renderer.setPixelRatio(window.devicePixelRatio);

        this.scene = new THREE.Scene();
        this.scene.background = new THREE.Color(0x222222);

const geometry = new THREE.BoxGeometry(2, 2, 2);


const material = new THREE.MeshStandardMaterial({
    color: 0x00aaff
});

const cube = new THREE.Mesh(geometry, material);

this.scene.add(cube);

const light = new THREE.DirectionalLight(0xffffff, 3);

light.position.set(2, 3, 5);

this.scene.add(light);


        this.camera = new Camera(
            this.viewport.clientWidth,
            this.viewport.clientHeight
        );

        this.resize();

        window.addEventListener("resize", this.resize);

        this.animate();

    }

    private resize = (): void => {

        const width = this.viewport.clientWidth;
        const height = this.viewport.clientHeight;

        if (width === 0 || height === 0) return;

        this.renderer.setSize(width, height, false);

        this.camera.camera.aspect = width / height;
        this.camera.camera.updateProjectionMatrix();

    }

    private animate = (): void => {

        requestAnimationFrame(this.animate);

        this.handleInput();

        this.renderer.render(
            this.scene,
            this.camera.camera
        );

    }

    private handleInput() : void {
        let pos = this.inputHandler.getMousePosition();

        if(this.inputHandler.isReleased(InputTarget.A)){
        }

        if(this.inputHandler.isReleased(InputTarget.LEFT)){
        }
    }

}

