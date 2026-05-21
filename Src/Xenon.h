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
#include <stack>
#include <memory>

#include "Config.h"
#include "Vectors.h"
#include "3rdParty/SimdJson/simdjson.h"

#ifndef DIST
	//#include "3rdParty/Hydrofiler/Hydrofiler.h"
#endif


#ifndef XE_VEC2_IMPL
	#define XE_VEC2  Xenon::Vec2
#else
	#define XE_VEC2 XE_VEC2_IMPL;
#endif

#ifndef XE_VEC3_IMPL
	#define XE_VEC3  Xenon::Vec3
#else
	#define XE_VEC3  XE_VEC3_IMPL;
#endif

#ifndef XE_VEC4_IMPL
	#define XE_VEC4  Xenon::Vec4
#else
	#define XE_VEC4  XE_VEC4_IMPL;
#endif

#ifndef XE_MAT4_IMPL
	#define XE_MAT4  Xenon::Mat4
#else
	#define XE_MAT4  XE_MAT4_IMPL;
#endif

#ifndef XE_MAT3_IMPL
	#define  XE_MAT3  Xenon::Mat3
#else
	#define XE_MAT3   XE_MAT3_IMPL;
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
	#define XE_ERROR(x) XE_LOG_ERROR_IMPL(x)
#else
	#define XE_ERROR(X)
#endif

#ifdef XE_LOG_WARNS_IMPL
	#define XE_WARNS(x) XE_LOG_WARNS_IMPL(x)
#else
	#define X_WARNS(X)
#endif

#ifdef XE_LOG_INFO_IMPL
	#define XE_INFO(x) XE_LOG_INFO_IMPL(x)
#else
	#define XE_INFO(X)
#endif


/*
	Default Data Structures
	maybe overwritten by the user

*/

#ifdef XE_STRUCTURE_VECTOR
	#define XE_VECTOR XE_STRUCTURE_VECTOR
#else
	#define XE_VECTOR std::vector
#endif

#ifdef XE_STRUCTURE_MAP
	#define XE_MAP XE_STRUCTURE_MAP
#else
	#define XE_MAP std::unordered_map
#endif

#ifdef XE_STRUCTURE_STRING
	#define XE_STRING XE_STRUCTURE_STRING
#else
	#define XE_STRING std::string
#endif

/*

	Default Streaming Functions
	maybe overwritten by user

*/

#ifdef XE_STREAM_READ_IMPL

	#define XE_STREAM_READ(Path) XE_STREAM_READ_IMPL(Path)

#else
	#define XE_STREAM_READ(Path, Bytes) Xenon::StreamRead(Path, Bytes);
#endif

#ifdef XE_STREAM_WRITE_IMPL
	#define XE_STREAM_WRITE(Path, Data) XE_STREAM_READ_IMPL(Path, Data)
#else
	#define XE_STREAM_WRITE(Path, Data) Xenon::StreamWrite(Path, Data);
#endif



//Xenon namespace used for all Xenon related functions and structures
namespace Xenon 
{



#ifndef XE_STREAM_READ_IMPL
	void* StreamRead(const XE_STRING& pPath, uint64_t& pByteSize);
#endif

#ifndef XE_STREAM_WRITE_IMPL
	XE_STRING StreamWrite(const XE_STRING& pPath, XE_STRING& Data);
#endif



	/*
		the Core structures for gltf models
	*/

	//Forward-Declaration
	class  Loader;
	class  Model;
	struct Scene;
	struct Node;
	struct Mesh;
	struct Camera;
	struct Primitive;
	struct Vertex;
	struct Matrial;
	struct BinaryData;
	struct BufferView;
	struct Accessor;
	struct Image;
	struct Sampler;
	struct Texture;
	struct Material;


	enum LoadFlags_ {
		//Material loading settings
		LF_DEFAULT_MATERIAL  = 1 * 1, // Default state (Loads everything)
		LF_NO_MATERIAL       = 2 * 1, // Uses the engines default material for all primitives (all primitives share a single material)
		LF_BASE_COLOR_ONLY   = 3 * 1, // Only loads in base color textures and ignores others
		LF_BASE_NORMAL_ONLY  = 4 * 1, // Only loads in base color and normals maps and ignores others 

		//Transform settings
		LF_DEFAULT_TRANSFORM = 1 * 10, // Default Transformations.
		LF_NO_TRANSFORM      = 2 * 10, // Ignores All transformations.
		LF_IGNORE_MATRIX     = 3 * 10, // Only ignores supplied matrices.
		LF_IGNORE_TRS        = 4 * 10, // Only ignores supplied TRS values.


		LF_DEFAULT           = LF_DEFAULT_MATERIAL + LF_DEFAULT_TRANSFORM
	};

	/*
		Supported Formats:
	*/

	enum FILE_FORMAT {FORMAT_GLTF, FORMAT_GLB, FORMAT_INVALID};


	enum BinaryTarget {
		BIN_UNSPECIFIED,
		BIN_IMAGE,
		BIN_GEOMETRY,
		BIN_MISC
	};

	enum ArrayType {
		TYPE_SCALER = 1,
		TYPE_VEC2 = 2,
		TYPE_VEC3 = 3,
		TYPE_VEC4 = 4,
		TYPE_MAT2 = 4,
		TYPE_MAT3 = 9,
		TYPE_MAT4 = 16
	};

	enum DataType {
		SIGNED_BYTE    = 5120,
		UNSIGNED_BYTE  = 5121,
		SIGNED_SHORT   = 5122,
		UNSIGNED_SHORT = 5123,
		UNSIGNED_INT   = 5125,
		FLOAT          = 5126
	};


	enum TextureWrap {
		CLAMP_TO_EDGE   = 33071,
		MIRRORED_REPEAT = 33648,
		REPEAT			= 10497
	};

	enum TextureFilter {
		NEAREST					= 9728,
		LINEAR					= 9729,
		NEAREST_MIPMAP_NEAREST  = 9984,
		LINEAR_MIPMAP_NEAREST   = 9985,
		NEAREST_MIPMAP_LINEAR   = 9986,
		LINEAR_MIPMAP_LINEAR    = 9987
	};


	enum AlphaMode{
		OPAQUE,
		MASK,
		BLEND
	};

	/*
		Buffer Storage:
	*/

	struct BinaryData
	{

		BinaryData() = default;
		BinaryData(uint64_t pLength, void* pData);
	   ~BinaryData();

	   //Move & Copy
		BinaryData(BinaryData&& pOther);
		BinaryData(const BinaryData& pOther);

		BinaryData& operator=(BinaryData&& pOther);
		BinaryData& operator=(const BinaryData& pOther);

		operator void*();

		void Copy(const BinaryData& pData, uint64_t pOffset = 0, int64_t pByteLength = -1);

		/*
			Lets you to fetch bytes within the Data
		*/
		uint8_t* operator[](uint64_t Index) const;

		/*
			Free's the allocated memory
		*/

		void Free();

		/*
			Makes a BinaryData object and copies the specified chunk of data to it.
		*/

		BinaryData SubData(uint64_t pOffset, uint64_t pByteLength) const;


		uint8_t*  Ptr         = nullptr;
		uint64_t  ByteLength  = 0;
	};


	/*

		Buffer View:
		A view into a buffer generally representing a subset of the buffer.

	*/

	struct BufferView
	{
		uint64_t Buffer     = 0; //The Buffer Index We're pointing to 
		size_t   ByteLength = 0; //The Length of the data
		size_t   ByteStride = 0; //Space between data
		size_t   ByteOffset = 0; //Start Offset in buffer

		//Specifies what this binary data is used for
		BinaryTarget Target = BIN_UNSPECIFIED;
	};


	/*
		Accessors:
		An accessor defines a method for retrieving data as typed arrays from within a buffer view
	*/

	struct Accessor
	{
		static ArrayType RetriveArrayTypeFromString(const std::string_view& pType);
		static uint32_t  RetriveTypeSize(DataType pEnum);

		BufferView Data;
		uint64_t   Count  = 0;
		uint64_t   Offset = 0;
		bool       Normalized = false;
		ArrayType  Type;
		DataType   ComponentType;
	};


	/*
		Sampler Objects specifiy how a texture should be sampled
	*/
	struct Sampler
	{
		//Wrapping mode of texture. Repeat by default
		TextureWrap WrapS = REPEAT; 
		TextureWrap WrapT = REPEAT;

		TextureFilter Mag = LINEAR;
		TextureFilter Min = LINEAR;
	};



	/*
		Image info required to load Textures
	*/

	struct ImageInfo
	{
		XE_STRING  URI;
		XE_STRING  MimeType;
		BufferView ImageBV;
		Sampler    Sampler;

	};





	/*
		Acuall Texture 
	*/

	struct Texture
	{
		BufferView    ImageData;
		Sampler       Sampler;
		int32_t		  Width    = 0;
		int32_t		  Height   = 0;
		int32_t       Channels = 0;
		uint16_t      TexCoordSet = 0; // Default TEXCOORD_0
	};


	struct Material
	{

		XE_STRING		Name = "Unnamed Material";
		Texture			BaseColorTexture;
		Texture			Occlusion;
		Texture         MetallicRoughnessTexture;
		Texture			Normal;
		Texture         Emissive;
		AlphaMode	    Alpha;

		XE_VEC4<float>         BaseColorFactor   = XE_VEC4<float>(1.0f);
		XE_VEC3<float>		   EmissiveFactor	 = XE_VEC3<float>(0.0f);
		float                  MetallicFactor    = 1.0f;
		float                  RoughnessFactor   = 1.0f;
		float				   OcclusionStrength = 1.0;
		float                  AlphaCutoff       = 0.5f;
		bool				   DoubleSided       = false;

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
	public:

		Primitive() = default;

		Primitive(const Primitive& pOther);
		Primitive(Primitive&& pOther);

		Primitive& operator=(const Primitive& pOther);
		Primitive& operator=(Primitive&& pOther);

		//Getter Functions
	private:
		Accessor Positions; 
		Accessor Normals;
		Accessor Tangents;
		Accessor TexCoord_0;
		Accessor TexCoord_1;
		Accessor Color_0;

		Accessor Indices;

		Material Material;

		uint16_t RenderMode = 4; //Triangles by Default
		
		friend class Loader;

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
	public:
		 Mesh() = default;
		~Mesh();

		Mesh(Mesh&& pOther);
		Mesh(const Mesh& pOther);

		Mesh& operator=(Mesh&& pOther);
		Mesh& operator=(const Mesh& pOther);


		//Primitive Access:
		Primitive  operator[](uint64_t pIndex);
		Primitive& at(uint64_t pIndex);

		inline size_t PrimitivesCount() { return Primitives.size(); }

	private:

		XE_STRING			 Name;
		XE_VECTOR<Primitive> Primitives;

		friend class Loader;
	};


/*
	Camera:
		Stores the information required to define a camera in 3D. such as:
			Projection Matrix (Most be Orthogonal or prespective)
*/

	enum CameraType {XE_CAMERA_PRESPECTIVE, XE_CAMERA_ORTHOGONAL};
	struct Camera 
	{
		//XE_Mat4 View;
		//XE_Mat4 Projection;
		CameraType Type;
	};


	/*

		Node:
			Storage for meshes & trs properties

	*/

	struct Node
	{

		Node() = default;

		Node(Node&& pOther);
		Node(const Node& pOther);

		Node& operator=(Node&& pOther);
		Node& operator=(const Node& pOther);


		XE_VECTOR<Node>     Childern;
		XE_STRING			Name;

		Mesh   Mesh;
		Camera Camera;

		//TRS
		XE_VEC4<float> Rotation       = XE_VEC4<float>(0.0f, 0.0f, 0.0f, 1.0f);
		XE_VEC3<float> Translation    = XE_VEC3<float>(0.0f);
		XE_VEC3<float> Scale          = XE_VEC3<float>(1.0f);

		//Matrix
		XE_MAT4 LocalTransform = XE_MAT4();
	};


/*

	Scene:
		Stores Nodes
*/

	struct Scene
	{
	public:

		Scene() = default;

		Scene(Scene&& pOther);
		Scene(const Scene&  pOther);

		Scene& operator=(Scene&& pOther);
		Scene& operator=(const Scene&  pOther);


		Node  operator[](size_t pIndex);
		Node& at(size_t pIndex);

		inline std::vector<Node>::iterator begin() { return Nodes.begin(); }
		inline std::vector<Node>::iterator end()   { return Nodes.end(); }

		inline std::string GetName() { return Name; }
		inline size_t NodeCount() { return Nodes.size(); }

	private:
		XE_STRING         Name;
		XE_VECTOR<Node>   Nodes;

		friend class Loader;
	};



	/*

		Model:
			The Entirity of a gltf file. stores properties such as:
				Scenes
				Default scene
				Asset info

	*/
	class Model
	{
	public:

		Model();
		~Model();

		Model(const Model& pOther);
		Model(Model&& pOther);

		Model& operator=(const Model& pOther);
		Model& operator=(Model&& pOther);


		inline XE_VECTOR<Scene>::iterator begin() { return m_Scenes.begin(); }
		inline XE_VECTOR<Scene>::iterator end() { return m_Scenes.end(); }


		inline std::string Generator() { return m_Generator; }
		inline std::string CopyRight() { return m_CopyRight; }
		inline std::string Version() { return m_Version; }

	private:
		//Meta Data About file
		XE_STRING m_Generator;
		XE_STRING m_CopyRight;
		XE_STRING m_Version;


		int32_t      m_DefaultScene = -1;

		//Stores the available scenes
		XE_VECTOR<Scene>       m_Scenes;
		XE_VECTOR<BinaryData>  m_Buffers;

		friend class Loader;
	};







	class Loader
	{
	public:


		static Model Load(const XE_STRING&  pPath, uint32_t pFlags = LF_DEFAULT);


	private:

		static uint32_t LoadJson(BinaryData& pJson);
		static uint32_t LoadGLB(BinaryData& pData);

		static void RetriveFileFormat(const XE_STRING& pPath);
		static void ExtractFilePath(const XE_STRING&   pPath);

		static uint32_t    LoadSceneFromJson		(simdjson::ondemand::document_reference pGLTF);
		static uint32_t    LoadNodesFromJson		(simdjson::ondemand::document_reference pGLTF);
		static uint32_t    LoadBuffersFromJson		(simdjson::ondemand::document_reference pGLTF);
		static uint32_t    LoadBufViewFromJson		(simdjson::ondemand::document_reference pGLTF);
		static uint32_t    LoadAccessorsFromJson	(simdjson::ondemand::document_reference pGLTF);
		static uint32_t    LoadMeshesFromJson		(simdjson::ondemand::document_reference pGLTF);
		static uint32_t    LoadPrimitivesFromJson	(simdjson::ondemand::array pPrimitives, XE_VECTOR<Primitive>& pGroup);


		static AlphaMode   RetriveAlphaModeFromString(const std::string_view& pOther);

		static uint32_t    LoadMaterials            (simdjson::ondemand::document_reference pGLTF);
		
		static uint32_t    SetMetallicRoughness (simdjson::ondemand::object pMetallicRoughness, Material& pMaterial);

		static Texture	   LookUpTexture(simdjson::ondemand::object pTextureInfo);

		static uint32_t    LoadImageRefsFromJson	(simdjson::ondemand::document_reference pGLTF);
		static uint32_t    LoadSamplersFromJson     (simdjson::ondemand::document_reference pGLTF);
		static uint32_t    LoadTexturesFromJson	    (simdjson::ondemand::document_reference pGLTF);



	public:


		struct GLTFNode
		{
			GLTFNode() = default;

			GLTFNode(const GLTFNode& pOther)            = delete;
			GLTFNode& operator=(const GLTFNode& pOther) = delete;


			GLTFNode(GLTFNode&& pOther);

			XE_VECTOR<size_t> Children;
			XE_VECTOR<Node>*  PointerToParent = nullptr;
			Node			  MainNode;

		};


		struct TextureInfo
		{
			ImageInfo Image;
			Sampler   Sampler;
		};

		//Temporary Buffers
		static XE_VECTOR<GLTFNode>          s_Nodes;
		static XE_VECTOR<BufferView>	    s_BufferViews;
		static XE_VECTOR<Accessor>          s_Accessors;
		static XE_VECTOR<Mesh>		        s_Meshes;
		static XE_VECTOR<ImageInfo>         s_ImagesInfo;
		static XE_VECTOR<Sampler>           s_Samplers;
		static XE_VECTOR<TextureInfo>       s_TexturesInfo;
		static XE_VECTOR<Material>			s_Materials;

		static XE_MAP<uint64_t, Texture>   s_TextureLookUp;

		static BinaryData  s_GlbBinary;

		static FILE_FORMAT s_CurrentFormat;

		static LoadFlags_  s_MaterialFlag;
		static LoadFlags_  s_TransformFlag;

		static Model*      s_CurrentModel;

		static XE_STRING   s_RootPath;
	};


};

