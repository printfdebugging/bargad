#ifndef ENGINE_CAMERA_H
#define ENGINE_CAMERA_H

#include "engine/types.h"

enum CameraType
{
	CAMERA_TYPE_PERSPECTIVE = 0,
	CAMERA_TYPE_ORTHOGRAPHIC = 1,
};

struct PerspectiveCamera
{
	f32 aspect;      /*! @brief aspect ratio of the viewport */
	f32 yfov;        /*! @brief field of view in y, in radians */
	f32 znear, zfar; /*! @brief coordinates of the near and far clipping plane */
};

struct OrthographicCamera
{
	f32 xmag, ymag;  /*! @brief bounds, left = -xmag | right = xmag | bottom = -ymag | top = ymag */
	f32 znear, zfar; /*! @brief coordinates of the near and far clipping plane */
};

struct Camera
{
	enum CameraType type;
	union
	{
		struct PerspectiveCamera perspective;
		struct OrthographicCamera orthographic;
	};
};

#endif
