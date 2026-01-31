#pragma once
#include <glm/glm.hpp>

struct ViewProjection
{
    glm::mat4 view, projection;
};

class Camera
{
    public:
        Camera();

        const glm::vec3& GetPosition() const;
        void SetPosition(const glm::vec3& position);

        const glm::vec3& GetFront() const;
        void SetFront(const glm::vec3& front);

        const glm::vec3& GetUp() const;
        void SetUp(const glm::vec3& up);

        float GetAspectRatio() const;
        void SetAspectRatio(float aspectRatio);

        float GetNearPlane() const;
        void SetNearPlane(float nearPlane);

        float GetFarPlane() const;
        void SetFarPlane(float farPlane);

        const ViewProjection& GetViewProjection() const;
        void SetViewProjection(const ViewProjection& viewProjection);

        void CalculateViewProjection();

    private:
        glm::vec3 mPosition, mFront, mUp;
        float mAspectRatio, mFarPlane, mNearPlane, mFov;    
        ViewProjection mViewProjection;
};