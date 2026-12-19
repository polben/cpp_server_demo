import * as THREE from 'three';

import { Camera } from './rendering/camera.js';
import { MouseInput } from './input/input_handler.js';

// Get canvas
const canvas = document.getElementById("myCanvas");


// Get viewport
const viewport = document.getElementById("viewport");


// Create renderer
const renderer = new THREE.WebGLRenderer({

    canvas: canvas,
    antialias: true

});

renderer.setPixelRatio(window.devicePixelRatio);


// Create scene
const scene = new THREE.Scene();
scene.background = new THREE.Color(0x222222);


// Create camera
const camera = new Camera(
    viewport.clientWidth,
    viewport.clientHeight
);

// Handle viewport resizing
function resize() {

    const width = viewport.clientWidth;
    const height = viewport.clientHeight;

    // Resize renderer
    renderer.setSize(width, height, false);

    // Update camera aspect ratio
    camera.camera.aspect = width / height;

    // Update camera projection
    camera.camera.updateProjectionMatrix();

}

window.addEventListener("resize", resize);

resize();

document.getElementById("homeButton").addEventListener("click", () => {

    window.location.href = "index.html";

});


// Create mouse input
const mouseInput = new MouseInput(canvas);


// Create cube
const geometry = new THREE.BoxGeometry(2, 2, 2);

const material = new THREE.MeshStandardMaterial({
    color: 0x00aaff
});

const cube = new THREE.Mesh(geometry, material);

scene.add(cube);


// Add lighting
const light = new THREE.DirectionalLight(0xffffff, 3);
light.position.set(2, 3, 5);

scene.add(light);

function animate(time) {

    // Update mouse input
    mouseInput.update(time);


    // Camera orbit
    if (mouseInput.isDown("left")) {

        const delta = mouseInput.deltaTimeScaled;

        camera.orbit(delta.x, delta.y);

    }


    // Mouse button events
    if (mouseInput.isPressed("right")) {
        console.log("Right button pressed!");
    }

    if (mouseInput.isReleased("right")) {
        console.log("Right button released!");
    }


    // Render
    renderer.render(scene, camera.camera);

    requestAnimationFrame(animate);


}

requestAnimationFrame(animate);

