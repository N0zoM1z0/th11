#include "StageLayerDrawing.hpp"

// D3DX-style vector values used for the rounded intermediate calculations.
struct ProjectionVector : D3DVECTOR
{
    ProjectionVector() {}
    ProjectionVector(float px, float py, float pz) { x = px; y = py; z = pz; }

    static ProjectionVector __fastcall Sum(const CameraVector &a, const CameraVector &b)
    {
        const double &x = a.x;
        return ProjectionVector(static_cast<float>(x + b.x), a.y + b.y, a.z + b.z);
    }

    ProjectionVector __fastcall operator-(const ProjectionVector &b) const
    {
        return ProjectionVector(x - b.x, y - b.y, z - b.z);
    }
};

typedef char ProjectionVectorSize[(sizeof(ProjectionVector) == sizeof(CameraVector)) ? 1 : -1];

extern "C" D3DMATRIX *WINAPI D3DXMatrixTranslation(
    D3DMATRIX *output, float x, float y, float z);
extern "C" CameraVector *WINAPI D3DXVec3ProjectArray(
    CameraVector *output, unsigned int outputStride,
    const ProjectionVector *source, unsigned int sourceStride,
    const D3DVIEWPORT9 *viewport,
    const D3DMATRIX *projection, const D3DMATRIX *view,
    const D3DMATRIX *world, unsigned int count);

static inline float ProjectedLengthSq(const ProjectionVector *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

// Complete native 0x403950 object-culling algorithm. The 12 input positions
// are eight cuboid corners plus four samples on the middle X plane.
int __fastcall CullStageObject(const StageObjectDrawView *object,
    const CameraVector *offset, float maxDistanceSquared,
    const PerspectiveCameraView *camera)
{
    ProjectionVector corners[12];
    const ProjectionVector worldCenter = ProjectionVector(object->position.x + offset->x,
        object->position.y + offset->y, object->position.z + offset->z);
    const ProjectionVector eyePosition = ProjectionVector::Sum(camera->position, camera->eyeOffset);
    // Reuse the first corner slot as scratch for the distance test.
    corners[0] = worldCenter - eyePosition;
    const float distanceSquared = ProjectedLengthSq(&corners[0]);
    if (distanceSquared > maxDistanceSquared)
        return 1;

    const float half = 0.5f;
    const CameraVector halfExtents = {
        static_cast<float>(object->extents.x * half),
        static_cast<float>(object->extents.y * half),
        static_cast<float>(object->extents.z * half)
    };

    corners[0].x = static_cast<float>(object->position.x + halfExtents.x);
    corners[0].y = static_cast<float>(object->position.y + halfExtents.y);
    const double &halfDepth = static_cast<double>(halfExtents.z);
    const float upperZ = static_cast<float>(halfDepth + object->position.z);
    corners[0].z = upperZ;
    corners[1].x = static_cast<float>(object->position.x + halfExtents.x);
    corners[1].y = static_cast<float>(object->position.y + halfExtents.y);
    const float lowerZ = object->position.z - halfExtents.z;
    corners[1].z = lowerZ;
    corners[2].x = static_cast<float>(object->position.x + halfExtents.x);
    corners[2].y = static_cast<float>(object->position.y - halfExtents.y);
    corners[2].z = upperZ;
    corners[3].x = static_cast<float>(object->position.x + halfExtents.x);
    corners[3].y = static_cast<float>(object->position.y - halfExtents.y);
    corners[3].z = lowerZ;
    corners[4].x = static_cast<float>(object->position.x - halfExtents.x);
    corners[4].y = static_cast<float>(object->position.y + halfExtents.y);
    corners[4].z = upperZ;
    corners[5].x = static_cast<float>(object->position.x - halfExtents.x);
    corners[5].y = static_cast<float>(object->position.y + halfExtents.y);
    corners[5].z = lowerZ;
    corners[6].x = static_cast<float>(object->position.x - halfExtents.x);
    corners[6].y = static_cast<float>(object->position.y - halfExtents.y);
    corners[6].z = upperZ;
    corners[7].x = static_cast<float>(object->position.x - halfExtents.x);
    corners[7].y = static_cast<float>(object->position.y - halfExtents.y);
    corners[7].z = lowerZ;
    corners[8].x = object->position.x;
    corners[8].y = static_cast<float>(object->position.y - halfExtents.y);
    corners[8].z = lowerZ;
    corners[9].x = object->position.x;
    corners[9].y = static_cast<float>(object->position.y + halfExtents.y);
    corners[9].z = lowerZ;
    corners[10].x = object->position.x;
    corners[10].y = static_cast<float>(object->position.y - halfExtents.y);
    corners[10].z = upperZ;
    corners[11].x = object->position.x;
    corners[11].y = static_cast<float>(object->position.y + halfExtents.y);
    corners[11].z = upperZ;

    D3DMATRIX translation;
    translation._12 = translation._13 = translation._14 = translation._21 =
    translation._23 = translation._24 = translation._31 = translation._32 =
    translation._34 = translation._41 = translation._42 = translation._43 = 0.0f;
    translation._11 = translation._22 = translation._33 = translation._44 = 1.0f;
    D3DXMatrixTranslation(&translation, offset->x, offset->y, offset->z);

    CameraVector projected[12];
    D3DXVec3ProjectArray(projected, sizeof(CameraVector), corners, sizeof(ProjectionVector),
        &camera->viewport, &camera->projection, &camera->view, &translation, 12);

    float smallestX = 424.0f, smallestY = 472.0f;
    float largestX = 24.0f, largestY = 8.0f;
    for (int i = 0; i < 12; ++i)
    {
        if (projected[i].z >= 0.0f && projected[i].z <= 1.0f)
        {
            if (projected[i].x < smallestX)
                smallestX = projected[i].x;
            else if (projected[i].x > largestX)
                largestX = projected[i].x;
            if (projected[i].y < smallestY)
                smallestY = projected[i].y;
            else if (projected[i].y > largestY)
                largestY = projected[i].y;
        }
    }
    if (largestX >= 32.0f && smallestX <= 416.0f &&
        largestY >= 16.0f && smallestY <= 464.0f)
        return 0;
    return 1;
}
