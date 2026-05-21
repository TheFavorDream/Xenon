#include "Xenon.h"
#include "SimdJson/simdjson.h"


void* operator new(size_t BytesToAllocate)
{
#ifdef X_NEW_IMPL
	return X_NEW_IMPL(BytesToAllocate);
#else
	return malloc(BytesToAllocate);
#endif // X_NEW_IMPL
}

void operator delete(void* Pointer)
{
#ifdef X_DELETE_IMPL
	return X_DELETE_IMPL(Pointer);
#else
	return free(Pointer);
#endif

}


/*
	Xenon Vector Definition:
*/
namespace Xenon 
{

/*


	Model Class Implementation

*/



	Model::Model():
		m_Scenes(XE_VECTOR<Scene>(0))
	{
		m_Buffers.reserve(3);
	}

	Model::~Model()
	{
		m_Buffers.clear();
	}


	Model::Model(const Model& pOther)
	{
		m_CopyRight    = pOther.m_CopyRight;
		m_Generator    = pOther.m_Generator;
		m_Version      = pOther.m_Version;


		//m_Buffers	   = pOther.m_Buffers;
		m_Scenes       = pOther.m_Scenes;
		m_DefaultScene = pOther.m_DefaultScene;
	}

	Model::Model(Model&& pOther)
	{
		m_CopyRight    = std::move(pOther.m_CopyRight);
		m_Generator    = std::move(pOther.m_Generator);
		m_Version      = std::move(pOther.m_Version);

		m_Scenes       = std::move(pOther.m_Scenes);
		m_Buffers	   = std::move(pOther.m_Buffers);
		m_DefaultScene = pOther.m_DefaultScene;

	}


	Model& Model::operator=(const Model& pOther)
	{
		if (&pOther != this)
		{
			m_CopyRight    = pOther.m_CopyRight;
			m_Generator    = pOther.m_Generator;
			m_Version      = pOther.m_Version;

			m_Scenes       = pOther.m_Scenes;
		//	m_Buffers      = pOther.m_Buffers;
			m_DefaultScene = pOther.m_DefaultScene;

		}
		return *this;
	}

	Model& Model::operator=(Model&& pOther)
	{
		if (&pOther != this)
		{
			m_CopyRight	   = std::move(pOther.m_CopyRight);
			m_Generator	   = std::move(pOther.m_Generator);
			m_Version	   = std::move(pOther.m_Version);

			m_Buffers      = std::move(pOther.m_Buffers);
			m_Scenes       = std::move(pOther.m_Scenes);
			m_DefaultScene = pOther.m_DefaultScene;
		}
		return *this;
	}





#ifndef XE_STREAM_READ_IMPL

	void* StreamRead(const XE_STRING& pPath, uint64_t& pByteSize)
	{

		std::ifstream SourceFile(pPath, std::ios::binary);
		if (!SourceFile.is_open())
		{
			XE_ERROR("Cannot Open the file");
			pByteSize = 0;
			return nullptr;
		}

		//Retrive the size:
		SourceFile.seekg(0, SourceFile.end);
		pByteSize = SourceFile.tellg();
		SourceFile.seekg(0, SourceFile.beg);



		char* Data = new char[pByteSize];
		SourceFile.read(Data, pByteSize);

		SourceFile.close();
		return (void*)Data;
	}
#endif

#ifndef XE_STREAM_WRITE_IMPL
	XE_STRING StreamWrite(const XE_STRING& pPath, XE_STRING& Data)
	{
		return XE_STRING();
	}
#endif




/*

	Binary Data Implementation

*/


	BinaryData::BinaryData(uint64_t pLength, void* pData)
	{
		ByteLength = pLength;
		Ptr = new uint8_t[ByteLength];
		memcpy((void*)Ptr, pData, ByteLength);
	}

	BinaryData::~BinaryData()
	{
		Free();
	}

	BinaryData::BinaryData(BinaryData&& pOther)
	{
		Ptr         = pOther.Ptr;
		ByteLength  = pOther.ByteLength;


		pOther.Ptr         = nullptr;
		pOther.ByteLength  = 0;
	}

	BinaryData::BinaryData(const BinaryData& pOther)
	{
	
		if (pOther.Ptr != nullptr)
		{
			Ptr = new uint8_t[pOther.ByteLength]; //Allocate new memory

			//Copy
			memcpy((void*)Ptr, (void*)pOther.Ptr, pOther.ByteLength);

			ByteLength = pOther.ByteLength;

		}
	}

	BinaryData& BinaryData::operator=(BinaryData&& pOther)
	{
		if (&pOther == this)
			return *this;

		Ptr = pOther.Ptr;
		ByteLength  = pOther.ByteLength;



		pOther.Ptr         = nullptr;
		pOther.ByteLength  = 0;

		return *this;

	}

	
	BinaryData& BinaryData::operator=(const BinaryData& pOther)
	{
		if (&pOther == this)
			return *this;
		if (pOther.Ptr != nullptr)
		{
			Ptr = new uint8_t[pOther.ByteLength]; //Allocate new memory

			//Copy
			memcpy((void*)Ptr, (void*)pOther.Ptr, pOther.ByteLength);

			ByteLength  = pOther.ByteLength;

		}
		return *this;
	}

	BinaryData::operator void*()
	{
		return (void*)(Ptr);
	}

	void BinaryData::Copy(const BinaryData& pData, uint64_t pOffset, int64_t pByteLength) 
	{
		Free(); //Free previously allocated memory if any

		ByteLength = (pByteLength > -1) ? pByteLength : pData.ByteLength;
		Ptr        = new uint8_t[ByteLength];

		memcpy((void*)Ptr, (void*)pData[pOffset], ByteLength);

	}
	
	uint8_t* BinaryData::operator[](uint64_t Index) const
	{
		XE_ASSERT("Out Of Bound", (Index >= ByteLength));
		return Ptr + Index;
	}

	void BinaryData::Free() 
	{
		if (Ptr)
			XE_INFO("Binary Deleted");
		delete[] Ptr;
		ByteLength = 0;
		Ptr = nullptr;
	}


	BinaryData BinaryData::SubData(uint64_t pOffset, uint64_t pByteLength) const
	{

		XE_ASSERT("Invalid offset value", (pOffset >= pByteLength));
		XE_ASSERT("Out of Bound", (pOffset >= ByteLength) || (pByteLength > ByteLength));

		BinaryData Chunk;
		Chunk.ByteLength = pByteLength;
		Chunk.Ptr = new uint8_t[Chunk.ByteLength];

		memcpy((void*)Chunk.Ptr, (void*)Ptr, Chunk.ByteLength);

		return std::move(Chunk);
	}






	/*
	
		Accessor Implementation:
	
	*/

	uint32_t Accessor::RetriveTypeSize(DataType pEnum)
	{
		switch (pEnum)
		{
		case SIGNED_BYTE:
			return 1;
		case UNSIGNED_BYTE:
			return 1;
		case SIGNED_SHORT:
			return 2;
		case UNSIGNED_SHORT:
			return 2;
		case UNSIGNED_INT:
			return 4;
		case FLOAT:
			return 4;
		}
		return UNSIGNED_BYTE;
	}

	ArrayType Accessor::RetriveArrayTypeFromString(const std::string_view& pType)
	{
		if (pType == "SCALAR")
			return TYPE_SCALER;
		else if (pType == "VEC2")
			return TYPE_VEC2;
		else if (pType == "VEC3")
			return TYPE_VEC3;
		else if (pType == "VEC4")
			return TYPE_VEC4;
		else if (pType == "MAT2")
			return TYPE_MAT2;
		else if (pType == "MAT3")
			return TYPE_MAT3;
		else if (pType == "MAT4")
			return TYPE_MAT4;

		return TYPE_SCALER;
	}


	/*
		Primitive:
	
	*/

	Primitive::Primitive(const Primitive& pOther)
	{
		Positions  = pOther.Positions;
		Normals    = pOther.Normals;
		Tangents   = pOther.Tangents;
		TexCoord_0 = pOther.TexCoord_0;
		TexCoord_1 = pOther.TexCoord_1;
		Color_0    = pOther.Color_0;
		Indices	   = pOther.Indices;
		Material   = pOther.Material;
		RenderMode = pOther.RenderMode;
	}

	Primitive::Primitive(Primitive&& pOther)
	{
		Positions  = pOther.Positions;
		Normals    = pOther.Normals;
		Tangents   = pOther.Tangents;
		TexCoord_0 = pOther.TexCoord_0;
		TexCoord_1 = pOther.TexCoord_1;
		Color_0    = pOther.Color_0;
		Indices    = pOther.Indices;
		Material   = pOther.Material;
		RenderMode = pOther.RenderMode;
	}

	Primitive& Primitive::operator=(const Primitive& pOther)
	{
		if (&pOther == this)
			return *this;

		Positions  = pOther.Positions;
		Normals    = pOther.Normals;
		Tangents   = pOther.Tangents;
		TexCoord_0 = pOther.TexCoord_0;
		TexCoord_1 = pOther.TexCoord_1;
		Color_0	   = pOther.Color_0;
		Indices    = pOther.Indices;
		Material   = pOther.Material;
		RenderMode = pOther.RenderMode;
		return *this;
	}

	Primitive& Primitive::operator=(Primitive&& pOther)
	{
		if (&pOther == this)
			return *this;

		Positions  = pOther.Positions;
		Normals    = pOther.Normals;
		Tangents   = pOther.Tangents;
		TexCoord_0 = pOther.TexCoord_0;
		TexCoord_1 = pOther.TexCoord_1;
		Color_0    = pOther.Color_0;
		Indices    = pOther.Indices;
		Material   = pOther.Material;
		RenderMode = pOther.RenderMode;
		return *this;
	}


	/*
		Mesh Implementation:
	*/

	Mesh::~Mesh()
	{
		Primitives.clear();
		Name.clear();
	}

	Mesh::Mesh(Mesh&& pOther)
	{
		Primitives = std::move(pOther.Primitives);
		Name       = std::move(pOther.Name);
	}

	Mesh::Mesh(const Mesh& pOther)
	{
		Name       = pOther.Name;
		Primitives = pOther.Primitives;
	}

	Mesh& Mesh::operator=(Mesh&& pOther)
	{
		Primitives = std::move(pOther.Primitives);
		Name       = std::move(pOther.Name);
		return *this;
	}

	Mesh& Mesh::operator=(const Mesh& pOther)
	{
		Name = pOther.Name;
		Primitives = pOther.Primitives;
		return *this;
	}

	Primitive Mesh::operator[](uint64_t pIndex)
	{
		XE_ASSERT("Out of Primitive Vector Range", (pIndex >= Primitives.size()));
		return Primitives[pIndex];
	}

	Primitive& Mesh::at(uint64_t pIndex)
	{
		XE_ASSERT("Out of Primitive Vector Range", (pIndex >= Primitives.size()));
		return Primitives.at(pIndex);
	}

	/*
		Node Implementation:
	
	*/

	Node::Node(Node&& pOther)
	{
		Name   = std::move(pOther.Name);
		Mesh   = std::move(pOther.Mesh);
		Camera = pOther.Camera;

		Translation    = pOther.Translation;
		Rotation	   = pOther.Rotation;
		Scale		   = pOther.Scale;

		LocalTransform = pOther.LocalTransform;
	}

	Node::Node(const Node& pOther)
	{
		Name   = pOther.Name;
		Mesh   = pOther.Mesh;
		Camera = pOther.Camera;

		Translation = pOther.Translation;
		Rotation    = pOther.Rotation;
		Scale	    = pOther.Scale;

		LocalTransform = pOther.LocalTransform;
	}

	Node& Node::operator=(Node&& pOther)
	{
		Name   = std::move(pOther.Name);
		Mesh   = std::move(pOther.Mesh);
		Camera = pOther.Camera;

		Translation = pOther.Translation;
		Rotation    = pOther.Rotation;
		Scale       = pOther.Scale;

		LocalTransform = pOther.LocalTransform;
		return *this;
	}

	Node& Node::operator=(const Node& pOther)
	{
		Name   = pOther.Name;
		Mesh   = pOther.Mesh;
		Camera = pOther.Camera;

		Translation = pOther.Translation;
		Rotation    = pOther.Rotation;
		Scale       = pOther.Scale;

		LocalTransform = pOther.LocalTransform;
		return *this;
	}


	Loader::GLTFNode::GLTFNode(GLTFNode&& pOther)
	{
		MainNode = std::move(pOther.MainNode);
		Children = std::move(pOther.Children);
		PointerToParent = pOther.PointerToParent;
	}

	Scene::Scene(Scene&& pOther)
	{
		Name  = std::move(pOther.Name);
		Nodes = std::move(pOther.Nodes);
	}

	Scene::Scene(const Scene& pOther)
	{
		Name  = pOther.Name;
		Nodes = pOther.Nodes;
	}

	Scene& Scene::operator=(Scene&& pOther)
	{
		if (&pOther == this)
			return *this;

		Name  = std::move(pOther.Name);
		Nodes = std::move(pOther.Nodes);
		return *this;
	}

	Scene& Scene::operator=(const Scene& pOther)
	{
		if (&pOther == this)
			return *this;
		Name  = std::move(pOther.Name);
		Nodes = std::move(pOther.Nodes);
	}

	Node Scene::operator[](size_t pIndex)
	{
		XE_ASSERT("Out of Nodes Vector Range", (pIndex >= Nodes.size()));
		return Nodes[pIndex];
	}

	Node& Scene::at(size_t pIndex)
	{
		XE_ASSERT("Out of Nodes Vector Range", (pIndex >= Nodes.size()));
		return Nodes.at(pIndex);
	}





};


