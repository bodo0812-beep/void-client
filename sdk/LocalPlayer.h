#pragma once
#include "Vector3.h"
#include <Windows.h>

class LocalPlayer {
public:
    // Get the current 3D position of the player (X, Y, Z)
    Vector3 GetPosition() {
        if (!this) return Vector3(0, 0, 0);
        // Offset for Player Position in 1.21.2 (Typically around 0x4C0 or found via VTable)
        return *reinterpret_cast<Vector3*>(reinterpret_cast<uintptr_t>(this) + 0x4C0);
    }

    // Set the current 3D position of the player (Teleport / Fly)
    void SetPosition(const Vector3& pos) {
        if (!this) return;
        *reinterpret_cast<Vector3*>(reinterpret_cast<uintptr_t>(this) + 0x4C0) = pos;
    }

    // Get velocity (movement speed vector)
    Vector3 GetVelocity() {
        if (!this) return Vector3(0, 0, 0);
        return *reinterpret_cast<Vector3*>(reinterpret_cast<uintptr_t>(this) + 0x4F8);
    }

    // Set velocity (Used for Speed, HighJump, and Fly)
    void SetVelocity(const Vector3& vel) {
        if (!this) return;
        *reinterpret_cast<Vector3*>(reinterpret_cast<uintptr_t>(this) + 0x4F8) = vel;
    }

    // Check if the player is currently touching the ground
    bool IsOnGround() {
        if (!this) return false;
        return *reinterpret_cast<bool*>(reinterpret_cast<uintptr_t>(this) + 0x1D8);
    }

    // Get camera rotations (Yaw and Pitch) - Critical for KillAura
    Vector2 GetRotations() {
        if (!this) return Vector2(0, 0);
        return *reinterpret_cast<Vector2*>(reinterpret_cast<uintptr_t>(this) + 0x908);
    }

    // Set camera rotations silently or visually
    void SetRotations(const Vector2& rot) {
        if (!this) return;
        *reinterpret_cast<Vector2*>(reinterpret_cast<uintptr_t>(this) + 0x908) = rot;
    }

    // Helper function to check if the player pointer is valid
    bool IsValid() {
        return this != nullptr;
    }
};