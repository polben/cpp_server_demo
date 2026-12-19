import * as THREE from 'three';

export class Camera {

    constructor(width, height) {

        // Camera properties
        this.position = new THREE.Vector3(2, 3, 4);
        this.focusPoint = new THREE.Vector3(0, 0, 0);

        // Three.js camera
        this.camera = new THREE.PerspectiveCamera(
            75,
            width / height,
            0.1,
            1000
        );

        // Right-handed coordinate system
        this.camera.up.set(0, 1, 0);

        // Initial camera position
        this.camera.position.copy(this.position);

        // Look at focus point
        this.focus();

    }


    // Point camera towards focus point
    focus() {

        this.camera.position.copy(this.position);

        this.camera.lookAt(this.focusPoint);

        this.camera.updateMatrixWorld();

    }


    // Orbit camera around focus point
    orbit(deltaX, deltaY, sensitivity = 0.005) {

        // Get current offset from focus point
        const offset = new THREE.Vector3();

        offset.subVectors(this.camera.position, this.focusPoint);

        // Convert offset to spherical coordinates
        const spherical = new THREE.Spherical();

        spherical.setFromVector3(offset);

        // Apply orbit rotation
        spherical.theta -= deltaX * sensitivity;
        spherical.phi -= deltaY * sensitivity;

        // Prevent singularities at the poles
        spherical.phi = THREE.MathUtils.clamp(
            spherical.phi,
            0.001,
            Math.PI - 0.001
        );

        // Convert spherical coordinates back to Cartesian
        offset.setFromSpherical(spherical);

        // Update camera position
        this.position.copy(this.focusPoint).add(offset);

        // Point camera towards focus point
        this.focus();

    }

}
