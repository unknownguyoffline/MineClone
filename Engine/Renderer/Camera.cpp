#include "Camera.hpp"
#include <glm/gtc/matrix_transform.hpp>

Camera::Camera()
    : mPosition(0,0,-1),
      mFront(0,0,1),
      mUp(0,1,0),
      mAspectRatio(800.f / 600.f),
      mFarPlane(100.f),
      mNearPlane(0.01f),
      mFov(90.f),
      mViewProjection()
{
    
}


const glm::vec3& Camera::GetPosition() const { return mPosition; }
void Camera::SetPosition(const glm::vec3& position) { mPosition = position; }

const glm::vec3& Camera::GetFront() const { return mFront; }
void Camera::SetFront(const glm::vec3& front) { mFront = front; }

const glm::vec3& Camera::GetUp() const { return mUp; }
void Camera::SetUp(const glm::vec3& up) { mUp = up; }

float Camera::GetAspectRatio() const { return mAspectRatio; }
void Camera::SetAspectRatio(float aspectRatio) { mAspectRatio = aspectRatio; }

float Camera::GetNearPlane() const { return mNearPlane; }
void Camera::SetNearPlane(float nearPlane) { mNearPlane = nearPlane; }

float Camera::GetFarPlane() const { return mFarPlane; }
void Camera::SetFarPlane(float farPlane) { mFarPlane = farPlane; }

const ViewProjection& Camera::GetViewProjection() const { return mViewProjection; }
void Camera::SetViewProjection(const ViewProjection& viewProjection) { mViewProjection = viewProjection; }

void Camera::CalculateViewProjection() 
{
    mViewProjection.view = glm::lookAt(mPosition, mPosition + mFront, mUp);
    mViewProjection.projection = glm::perspective(glm::radians(mFov), mAspectRatio, mNearPlane, mFarPlane);
    
}
