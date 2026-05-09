#define OLC_PGE_APPLICATION
#include "olcPixelGameEngine.h"
using namespace std;

struct vec3d
{
	float x, y, z;
};

struct triangle
{
	vec3d p[3];
};

struct mesh
{
	vector<triangle> tris;
};

struct mat4x4
{
	float m[4][4] = { 0 };
};

class MyRender : public olc::PixelGameEngine {
public:
	MyRender()
	{
		sAppName = "3D Demo";
	}

private:
	mesh meshCube;
	mat4x4 matProj, Rotx, Rotz;
	float theta;
	vec3d vCamera = { 0.0f, 0.0f, 0.0f };

	void VectorMultiplicaiton(vec3d& i, vec3d& o, mat4x4& m) {
		o.x = i.x * m.m[0][0] + i.y * m.m[1][0] + i.z * m.m[2][0] + m.m[3][0];
		o.y = i.x * m.m[0][1] + i.y * m.m[1][1] + i.z * m.m[2][1] + m.m[3][1];
		o.z = i.x * m.m[0][2] + i.y * m.m[1][2] + i.z * m.m[2][2] + m.m[3][2];
		float w = i.x * m.m[0][3] + i.y * m.m[1][3] + i.z * m.m[2][3] + m.m[3][3];

		if (w != 0) {
			o.x /= w; o.y /= w; o.z /= w;
		}
	}

public:
	bool OnUserCreate() override
	{
		meshCube.tris = {
			//South
			{0.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f},
			{0.0f, 0.0f, 0.0f,  1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f},

			//East
			{1.0f, 0.0f, 0.0f,  1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f},
			{1.0f, 0.0f, 0.0f,  1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f},

			//North
			{1.0f, 0.0f, 1.0f,  1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f},
			{1.0f, 0.0f, 1.0f,  0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f},

			//West
			{0.0f, 0.0f, 1.0f,  0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f},
			{0.0f, 0.0f, 1.0f,  0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f},

			//Top
			{0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f},
			{0.0f, 1.0f, 0.0f,  1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f},

			//Bottom
			{1.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f},
			{1.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f},
		};

		float a = float(ScreenHeight()) / float(ScreenWidth());
		float znear = 0.1f;
		float zfar = 1000.0f;
		float q = zfar / (zfar - znear);
		float Fov = 90.0f;
		float f = 1.0f / (tanf(Fov * 0.5f / 180.0f * 3.14159f));

		matProj.m[0][0] = a * f;
		matProj.m[1][1] = f;
		matProj.m[2][2] = q;
		matProj.m[3][2] = -znear;
		matProj.m[2][3] = 1;

		return true;
	}

	bool OnUserUpdate(float fElaspedtime) override
	{
		Clear(olc::BLACK);
		theta += 1.0f * fElaspedtime;

		Rotx.m[0][0] = 1;
		Rotx.m[1][1] = cos(theta);
		Rotx.m[1][2] = -sin(theta);
		Rotx.m[2][1] = sin(theta);
		Rotx.m[2][2] = cos(theta);
		Rotx.m[3][3] = 1;

		Rotz.m[0][0] = cos(theta);
		Rotz.m[0][1] = -sin(theta);
		Rotz.m[1][0] = sin(theta);
		Rotz.m[1][1] = cos(theta);
		Rotz.m[2][2] = 1;
		Rotz.m[3][3] = 1;

		for (auto tri : meshCube.tris) {
			triangle triProjected, triTranslated, triRotatedZ, triRotatedZX;
			VectorMultiplicaiton(tri.p[0], triRotatedZ.p[0], Rotz);
			VectorMultiplicaiton(tri.p[1], triRotatedZ.p[1], Rotz);
			VectorMultiplicaiton(tri.p[2], triRotatedZ.p[2], Rotz);

			VectorMultiplicaiton(triRotatedZ.p[0], triRotatedZX.p[0], Rotx);
			VectorMultiplicaiton(triRotatedZ.p[1], triRotatedZX.p[1], Rotx);
			VectorMultiplicaiton(triRotatedZ.p[2], triRotatedZX.p[2], Rotx);

			triTranslated = triRotatedZX;
			triTranslated.p[0].z += 3.0f;
			triTranslated.p[1].z += 3.0f;
			triTranslated.p[2].z += 3.0f;

			vec3d normal, line1, line2;

			line1.x = triTranslated.p[1].x - triTranslated.p[0].x;
			line1.y = triTranslated.p[1].y - triTranslated.p[0].y;
			line1.z= triTranslated.p[1].z - triTranslated.p[0].z;

			line2.x = triTranslated.p[2].x - triTranslated.p[0].x;
			line2.y = triTranslated.p[2].y - triTranslated.p[0].y;
			line2.z = triTranslated.p[2].z - triTranslated.p[0].z;

			normal.x = line1.y * line2.z - line1.z * line2.y;
			normal.y = line1.z * line2.x - line1.x * line2.z;
			normal.z = line1.x * line2.y - line1.y * line2.x;

			float l = sqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
			normal.x /= l; normal.y /= l; normal.z /= l;

			vec3d L_camera = { triTranslated.p[0].x - vCamera.x, triTranslated.p[0].y - vCamera.y,triTranslated.p[0].z - vCamera.z };
			vec3d light_direction = { 0.0f, 0.0f, -1.0f };

			// Normal dot Line_Camera < 0
			if ((normal.x * L_camera.x + normal.y * L_camera.y + normal.z * L_camera.z) < 0) {

				// lum dot normal 
				float lum = light_direction.x * normal.x + light_direction.y * normal.y + light_direction.z * normal.z;
				int brightness = (int)(255.0f * lum);

				VectorMultiplicaiton(triTranslated.p[0], triProjected.p[0], matProj);
				VectorMultiplicaiton(triTranslated.p[1], triProjected.p[1], matProj);
				VectorMultiplicaiton(triTranslated.p[2], triProjected.p[2], matProj);

				triProjected.p[0].x += 1.0f; triProjected.p[0].y += 1.0f;
				triProjected.p[1].x += 1.0f; triProjected.p[1].y += 1.0f;
				triProjected.p[2].x += 1.0f; triProjected.p[2].y += 1.0f;

				triProjected.p[0].x *= 0.5f * float(ScreenWidth());
				triProjected.p[0].y *= 0.5f * float(ScreenHeight());
				triProjected.p[1].x *= 0.5f * float(ScreenWidth());
				triProjected.p[1].y *= 0.5f * float(ScreenHeight());
				triProjected.p[2].x *= 0.5f * float(ScreenWidth());
				triProjected.p[2].y *= 0.5f * float(ScreenHeight());

				FillTriangle(triProjected.p[0].x, triProjected.p[0].y,
					triProjected.p[1].x, triProjected.p[1].y,
					triProjected.p[2].x, triProjected.p[2].y,
					olc::Pixel(brightness,brightness,brightness));
			}
		}
		return true;
	}
};

int main()
{
	MyRender demo;
	if (demo.Construct(256, 240, 4, 4))
		demo.Start();
	return 0;
}