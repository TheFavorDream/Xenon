/*

	Xenon - 2026
	By: Pouya Alizadeh

	Introduction:
		Xenon is a fast, easy to use, 3D Model loader.
		Formats supported: gltf, glb

		Xenon is NOT a rendering engine, only a loader
*/

#pragma once

#include <string>
#include <iostream>
#include <fstream>
#include <cassert>
#include <vector>
#include <unordered_map>
#include <memory>


#include "Config.h"

/*
	Internal Vector Definition of Xenon
*/

namespace Xenon
{

#ifndef XE_VEC2_IMPL
	struct Vec2
	{
		Vec2(float pVal) :
			X(pVal), Y(pVal)
		{}
		Vec2(float pX = 0.0f, float pY = 0.0f) :
			X(pX), Y(pY)
		{}

		union {
			float X = 0.0f;
			float R;
		};

		union {
			float Y = 0.0f;
			float G;
		};
	};
#endif


#ifndef XE_VEC3_IMPL
	struct Vec3
	{
		Vec3(float pVal) :
			X(pVal), Y(pVal), Z(pVal)
		{}
		Vec3(float pX = 0.0f, float pY = 0.0f, float pZ = 0.0f) :
			X(pX), Y(pY), Z(pZ)
		{}

		union {
			float X = 0.0f;
			float R;
		};

		union {
			float Y = 0.0f;
			float G;
		};

		union {
			float Z = 0.0f;
			float B;
		};
	};

#endif

#ifndef XE_VEC4_IMPL
	struct Vec4
	{
		Vec4(float pVal) :
			X(pVal), Y(pVal), Z(pVal), W(pVal)
		{}
		Vec4(float pX = 0.0f, float pY = 0.0f, float pZ = 0.0f, float pW = 0.0f) :
			X(pX), Y(pY), Z(pZ), W(pW)
		{}

		union {
			float X = 0.0f;
			float R;
		};

		union {
			float Y = 0.0f;
			float G;
		};
		union {
			float Z = 0.0f;
			float B;
		};
		union {
			float W = 0.0f;
		};
	};
#endif

};


#ifndef XE_VEC2_IMPL
	using XE_VEC2 = Xenon::Vec2;
#else
	using XE_VEC2 = XE_VEC2_IMPL;
#endif

#ifndef XE_VEC3_IMPL
	using XE_VEC3 = Xenon::Vec3;
#else
	using XE_VEC3 = XE_VEC3_IMPL;
#endif

#ifndef XE_VEC4_IMPL
		using XE_VEC4 = Xenon::Vec4;
#else
		using XE_VEC4 = XE_VEC4_IMPL;
#endif


/*
	Xenon Internal Assertions and logging
*/
#ifndef XE_LOG_ASSERT_IMPL
	#define XE_ASSERT(x, a) assert(x, a)
#else
	#define XE_ASSERT(x, a) XE_LOG_ASSERT_IMPL(x, a)
#endif

/*
	By Default logging is disabled.
	use this macros to attach Xenon's logging to your engine's logging system

*/
#ifdef XE_LOG_ERROR_IMPL
	#define XE_ERROR(x) XE_LOG_ERROR_IMPL
#else
	#define XE_ERROR(X)
#endif

#ifdef XE_LOG_WARNS_IMPL
	#define XE_WARNS(x) XE_LOG_WARNS_IMPL
#else
	#define X_WARNS(X)
#endif

#ifdef XE_LOG_INFO_IMPL
	#define XE_INFO(x) XE_LOG_INFO_IMPL
#else
	#define XE_INFO(X)
#endif



//Xenon namespace used for all Xenon related functions and structures
namespace Xenon 
{

	/*
		the Core structures for gltf models
	*/
	class  Scene;

	struct Mesh;
	struct Matrial;
	struct Camera;
	struct Primitive;
	struct Vertex;

	/*
		Temporary structures used to store intermediate data when loading gltf models. 
	*/

	struct Node;
	struct Accessor;
	struct BufferView;
	struct Buffer;


	enum LoadFlags_ {
		//Material loading settings
		LF_DEFAULT_MATERIAL  = 1 * 1, // Default state (Loads everything)
		LF_NO_MATERIAL       = 2 * 1, // Uses the engines default material for all primitives (all primitives share a single material)
		LF_EMPTY_MATERIAL    = 3 * 1, // Asigns a seprate material for all primitives (default factors with no textures)
		LF_BASE_COLOR_ONLY   = 4 * 1, // Only loads in base color textures and ignores others
		LF_BASE_NORMAL_ONLY  = 5 * 1, // Only loads in base color and normals maps and ignores others 

		//Transform settings
		LF_DEFAULT_TRANSFORM = 1 * 10, // Default Transformations.
		LF_NO_TRANSFORM      = 1 * 10, // Ignores All transformations.
		LF_IGNORE_MATRIX     = 2 * 10, // Only ignores supplied matrices.
		LF_IGNORE_TRS        = 3 * 10, // Only ignores supplied TRS values.


		LF_DEFAULT           = LF_DEFAULT_MATERIAL + LF_DEFAULT_TRANSFORM
	};

	/*
		Supported Formats:
	*/

	enum FILE_FORMAT {FORMAT_GLTF, FORMAT_GLB, FORMAT_INVALID};

	/*
		Load functions:
	*/

	Scene Load    (const std::string&  pPath,     LoadFlags_ pFlags = LF_DEFAULT);
	Scene LoadGLTF(std::string pData, LoadFlags_ pFlags = LF_DEFAULT);
	Scene LoadGLB (std::string pData, LoadFlags_ pFlags = LF_DEFAULT);



/*
	
	Scene:
		Stores the properties such as:
			Meshes
			Cameras
			Asset Properties
		Scene is the starting point of any Xenon-Loaded 3D File format
*/

	class Scene
	{
	public:




	public:
		static FILE_FORMAT RetriveFileFormat(const std::string& pPath);
	private:
		std::vector<Mesh>   Meshes;
		std::vector<Camera> Cameras;
	
		//Meta Data About file
		std::string GeneratorName;
		std::string CopyRight;
		std::string Version;

		friend Scene LoadGLTF(std::string pData,  LoadFlags_ pFlags);
		friend Scene LoadGLB (std::string pData,  LoadFlags_ pFlags);

	};


/*

	Mesh:
		Stores the properties of a mesh such as:
			Primitives
			TRS (Translation, Rotation, Scale)
		TRS is the result of combining parantal node transformations.

*/

	struct Mesh
	{
		std::vector<Primitive> Primitives;
		
		XE_VEC3 Scale;
		XE_VEC4 Rotate;
		XE_VEC3 Translate;
	};


/*
	Camera:
		Stores the information required to define a camera in 3D. such as:
			View Matrix       (Calculated from parental node transformations)
			Projection Matrix (Most be Orthogonal or prespective)
*/

	enum CameraType {X_CAMERA_PRESPECTIVE, X_CAMERA_ORTHOGONAL};
	struct Camera 
	{
		//X_Mat4 View;
		//X_Mat4 Projection;
		CameraType Type;
	};


/*

	Primitive:
		the actual renderable object in the scene.
		stores properties such as:
			Material
			Primitive Type
			Vertex Data
			Index  Data

*/

	struct Primitive 
	{
		int x;
	};

};

