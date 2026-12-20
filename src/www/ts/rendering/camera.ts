import * as THREE from "three";

export class Camera {

    // Camera properties
    public position: THREE.Vector3;
    public focusPoint: THREE.Vector3;

    // Three.js camera
    public camera: THREE.PerspectiveCamera;

    constructor(width: number, height: number) {

        this.position = new THREE.Vector3(2, 3, 4);
        this.focusPoint = new THREE.Vector3(0, 0, 0);

        this.camera = new THREE.PerspectiveCamera(
            75,
            width / height,
            0.1,
            1000
        );

        this.camera.up.set(0, 1, 0);
        this.camera.position.copy(this.position);

        this.focus();
    }

    // Point camera towards focus point
    public focus(): void {

        this.camera.position.copy(this.position);
        this.camera.lookAt(this.focusPoint);
        this.camera.updateMatrixWorld();

    }

    // Orbit camera around focus point
    public orbit(
        deltaX: number,
        deltaY: number,
        sensitivity: number = 0.005
    ): void {

        const offset = new THREE.Vector3();

        offset.subVectors(this.camera.position, this.focusPoint);

        const spherical = new THREE.Spherical();

        spherical.setFromVector3(offset);

        spherical.theta -= deltaX * sensitivity;
        spherical.phi -= deltaY * sensitivity;

        spherical.phi = THREE.MathUtils.clamp(
            spherical.phi,
            0.001,
            Math.PI - 0.001
        );

        offset.setFromSpherical(spherical);

        this.position.copy(this.focusPoint).add(offset);

        this.focus();
    }

}
