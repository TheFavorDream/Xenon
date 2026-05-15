
#include "Xenon.h"

namespace Xenon
{
	/*

		Loader Implementation


	*/


	//static variable definitions:
	XE_VECTOR<Loader::GLTFNode>	    Loader::s_Nodes;
	XE_VECTOR<BufferView>			Loader::s_BufferViews;
	XE_VECTOR<Accessor>				Loader::s_Accessors;
	XE_VECTOR<Mesh>					Loader::s_Meshes;

	FILE_FORMAT Loader::s_CurrentFormat;
	XE_STRING   Loader::s_RootPath;



	Model Loader::Load(const XE_STRING&  pPath, LoadFlags_ pFlags)
	{

		Loader::ExtractFilePath(pPath);
		Loader::RetriveFileFormat(pPath);

		BinaryData data;
		data.Ptr = (int8_t*)XE_STREAM_READ(pPath, data.ByteLength);


		switch (s_CurrentFormat)
		{
		case FORMAT_GLTF:
			return LoadGLTF(std::move(data), pFlags);
		case FORMAT_GLB:
			return LoadGLB(std::move(data), pFlags);
		}

		return std::move(Model());
	}



	Model Loader::LoadGLTF(BinaryData pData, LoadFlags_ pFlags)
	{
		auto Json = simdjson::padded_string((char*)pData.Ptr, pData.ByteLength);
		simdjson::ondemand::document Gltf = simdjson::ondemand::parser::get_parser().iterate(Json);


		Model model;


		//Retriving Asset
		if (Gltf["asset"]["generator"].has_value())
			model.m_Generator = std::string_view(Gltf["asset"]["generator"]);

		if (Gltf["asset"]["copyright"].has_value())
			model.m_CopyRight = std::string_view(Gltf["asset"]["copyright"]);

		if (Gltf["asset"]["version"].has_value())
			model.m_Version = std::string_view(Gltf["asset"]["version"]);

		if (Gltf["scene"].has_value())
			model.m_DefaultScene = int32_t(Gltf["scene"]);


		/*
			Buffers
		*/
		if (LoadBuffersFromJson(Gltf["buffers"].get_array(), model))
		{
			return std::move(Model());
		}


		/*
			Buffer Views:

		*/

		if (LoadBufViewFromJson(Gltf["bufferViews"].get_array()))
		{
			return std::move(Model());
		}


		/*
			Accessors:
		*/

		if (LoadAccessorsFromJson(Gltf["accessors"].get_array()))
		{
			return std::move(Model());
		}

		Loader::s_BufferViews.clear();


		/*
			Meshes:
		*/

		if (LoadMeshesFromJson(Gltf["meshes"].get_array()))
		{
			return std::move(Model());
		}
		Loader::s_Accessors.clear();



		/*

			node Loading:

		*/
		if (LoadNodesFromJson(Gltf["nodes"].get_array()))
		{
			return std::move(Model());
		}


		/*

			Scene Loading:

		*/
		if (LoadSceneFromJson(Gltf["scenes"].get_array(), model))
		{
			return std::move(Model());
		}

		Loader::s_Meshes.clear();
		Loader::s_Nodes.clear();



		return std::move(model);
	}

	Model Loader::LoadGLB(BinaryData pData, LoadFlags_ pFlags)
	{
		return std::move(Model());

	}





	void Loader::RetriveFileFormat(const XE_STRING& pPath)
	{


		/*
		Because it's not guaranteed that User Defined string has Substr() and find_last_of() functions,
		We have to Retrive the extension manaully
		*/


		XE_STRING Extension;
		for (size_t i = pPath.length() - 1; i >= 0; i--)
		{
			if (pPath[i] == '.')
				break;
			Extension = Extension + pPath[i];
		}


		//we check for ftgl (backwards of gltf) and blg (glb)
		//it may look stupid (because it is) but it's simple and it works so i don't care
		//we are going to use s_CurrentFormat flag always!

		if (Extension == "ftlg")
		{
			s_CurrentFormat = FORMAT_GLTF;
			return;
		}

		else if (Extension == "blg")
		{
			s_CurrentFormat = FORMAT_GLB;
			return;
		}

		s_CurrentFormat = FORMAT_INVALID;
	}


	void Loader::ExtractFilePath(const XE_STRING& pPath)
	{
		//just have to remove the file name from the rest

		for (int i = 0, j = pPath.length() - 1; i < j; i++)
		{
			if (pPath[j] != '\\' && pPath[j] != '/')
				j--;

			s_RootPath += pPath[i];
		}
		return;
	}


	uint32_t Loader::LoadSceneFromJson(simdjson::ondemand::array pScenes, Model& pCurrentModel)
	{
		//Scene Loading:

		for (auto scene : pScenes)
		{
			Scene NewScene;

			NewScene.Name = (scene["name"].has_value()) ? std::string_view(scene["name"]) : "Unnamed Scene";
			


			//Tree Construction:

			std::stack<GLTFNode> Stack;


			for (uint64_t NodeIndex : scene["nodes"])
			{
				GLTFNode& Current = Loader::s_Nodes[NodeIndex];
				Current.PointerToParent = &NewScene.Nodes;
				Stack.push(std::move(Current));
			}

			XE_VECTOR<Node>* CurrentNodes = nullptr;

			while (!Stack.empty())
			{
				GLTFNode Current = std::move(Stack.top());
				Stack.pop();

				CurrentNodes = Current.PointerToParent;

				CurrentNodes->push_back(std::move(Current.MainNode));

				for (uint64_t Children : Current.Children)
				{
					GLTFNode& Child = Loader::s_Nodes[Children];
					Child.PointerToParent = &(*CurrentNodes)[CurrentNodes->size()-1].Childern;
					Stack.push(std::move(Child));
				}
			}



			pCurrentModel.m_Scenes.push_back(std::move(NewScene));
		}
		return 0;
	}

	/*
		Loads the nodes from json file to memory for the purpose of tree construction
	*/
	uint32_t Loader::LoadNodesFromJson(simdjson::ondemand::array pNodes)
	{

		for (auto node: pNodes)
		{

			Loader::GLTFNode NewNode;

			//Child Nodes:
			if (node["children"].has_value())
			{
				for (uint64_t nodeIndex : node["children"])
				{
					NewNode.Children.push_back(nodeIndex);
				}
			}


			//Node Name:
			NewNode.MainNode.Name   = (node["name"].has_value()) ? std::string_view(node["name"]) : "UnNamed";

			//Node's Mesh
			int64_t MeshIndex   = (node["mesh"].has_value()) ? int64_t(node["mesh"]) : -1;

			if (MeshIndex != -1)
				NewNode.MainNode.Mesh = Loader::s_Meshes[MeshIndex];

			//Node's Camera
			int64_t CameraIndex = (node["camera"].has_value()) ? int64_t(node["camera"]) : -1;
			//if (CameraIndex != -1)



			if (node["matrix"].has_value())
			{

				float Values[16];

				size_t index = 0;
				for (double Val : node["matrix"])
				{
					Values[index] = (float)Val;
					index += 1;
				}

				NewNode.MainNode.LocalTransform = XE_MAT4(Values);
				Loader::s_Nodes.push_back(std::move(NewNode));
				continue;
			}


			//Node's Translation
			if (node["translation"].has_value())
			{
				float Translate[3] = { 0.0f, 0.0f, 0.0f };
				size_t index = 0;
				for (double Val : node["translation"])
				{
					Translate[index] = (float)Val;
					index += 1;
				}
				NewNode.MainNode.Translation = XE_VEC3(Translate);
			}

			//Node's Rotation
			if (node["rotation"].has_value())
			{
				float Rotation[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
				size_t index = 0;
				for (double Val : node["rotation"])
				{
					Rotation[index] = (float)Val;
					index += 1;
				}
				NewNode.MainNode.Rotation = XE_VEC4(Rotation);
			}

			//Node's Scale
			if (node["scale"].has_value())
			{
				float Scale[3] = { 1.0f, 1.0f, 1.0f };
				size_t index = 0;
				for (double Val : node["scale"])
				{
					Scale[index] = (float)Val;
					index += 1;
				}
				NewNode.MainNode.Scale = XE_VEC3(Scale);
			}
			

			Loader::s_Nodes.push_back(std::move(NewNode));

		}

		return 0;
	}

	uint32_t Loader::LoadBuffersFromJson(simdjson::ondemand::array pBuffers, Model& pCurrentModel)
	{
		for (auto buffer : pBuffers)
		{

			XE_INFO("Buffer Loading");

			XE_STRING URI;
			if (buffer["uri"].has_value())
			{
				buffer["uri"].get_string(URI);
			}

			BinaryData buffer;
			buffer.Ptr = (int8_t*)XE_STREAM_READ(s_RootPath + URI, buffer.ByteLength);

			if (!buffer.Ptr)
				XE_ERROR("Cannot Load Buffer");

			pCurrentModel.m_Buffers.push_back(std::move(buffer));
		}
		return 0;
	}

	uint32_t Loader::LoadBufViewFromJson(simdjson::ondemand::array pBufferViews)
	{

		for (auto bufferview : pBufferViews)
		{
			Loader::s_BufferViews.push_back(
				{
					((bufferview["buffer"].has_value()) ? int64_t(bufferview["buffer"]) : -1),
					size_t(bufferview["byteLength"]),
					((bufferview["byteStride"].has_value()) ? size_t(bufferview["byteStride"]) : 0),
					((bufferview["byteOffset"].has_value()) ? size_t(bufferview["byteOffset"]) : 0),
					((bufferview["target"].has_value())     ? uint32_t(bufferview["target"])   : 0)
				}
			);

		}

		return 0;
	}

	uint32_t Loader::LoadAccessorsFromJson(simdjson::ondemand::array pAccessors)
	{

		for (auto accessor : pAccessors)
		{
			XE_ASSERT("Currently Xenon does Not support sparse accessors", !accessor["bufferView"].has_value());

			Accessor NewAccessor;

			NewAccessor.Data          =  Loader::s_BufferViews[uint64_t(accessor["bufferView"])];
			NewAccessor.Count         = (uint64_t)accessor["count"];
			NewAccessor.ComponentType = (DataType)(uint64_t)accessor["componentType"];
			NewAccessor.Type		  = Accessor::RetriveArrayTypeFromString(accessor["type"]);
			NewAccessor.Normalized    = (accessor["normalized"].has_value()) ? bool(accessor["normalized"]) : false;
			NewAccessor.Offset        = (accessor["byteOffset"].has_value()) ? uint64_t(accessor["byteOffset"]) : 0;

			Loader::s_Accessors.push_back(NewAccessor);

		}

		return 0;
	}



	uint32_t Loader::LoadMeshesFromJson(simdjson::ondemand::array pMeshes)
	{


		for (auto mesh : pMeshes)
		{

			Mesh NewMesh;

			//Read Primitve indices
			LoadPrimitivesFromJson(mesh["primitives"], NewMesh.Primitives);

			//Read Name of the Mesh:
			if (mesh["name"].has_value())
				mesh["name"].get_string(NewMesh.Name);


			Loader::s_Meshes.push_back(std::move(NewMesh));
		}
		return 0;
	}

	uint32_t Loader::LoadPrimitivesFromJson(simdjson::ondemand::array pPrimitives, XE_VECTOR<Primitive>& pGroup)
	{

		for (auto primitive : pPrimitives)
		{
			Primitive NewPrimtive;

			if (primitive["indices"].has_value())
				NewPrimtive.Indices = Loader::s_Accessors[size_t(primitive["indices"])];

			if (primitive["mode"].has_value())
				NewPrimtive.RenderMode = int32_t(primitive["mode"]);

			simdjson::ondemand::object Attribute = primitive["attributes"];

			if (Attribute["POSITION"].has_value())
			{
				NewPrimtive.Positions = Loader::s_Accessors[size_t(Attribute["POSITION"])];
			}
			if (Attribute["NORMAL"].has_value())
			{
				NewPrimtive.Normals  = Loader::s_Accessors[size_t(Attribute["NORMAL"])];
			}
			if (Attribute["TANGENT"].has_value())
			{
				NewPrimtive.Tangents = Loader::s_Accessors[size_t(Attribute["TANGENT"])];
			}

			if (Attribute["TEXCOORD_0"].has_value())
			{
				NewPrimtive.TexCoord_0 = Loader::s_Accessors[size_t(Attribute["TEXCOORD_0"])];
			}

			if (Attribute["TEXCOORD_1"].has_value())
			{
				NewPrimtive.TexCoord_1 = Loader::s_Accessors[size_t(Attribute["TEXCOORD_1"])];
			}

			if (Attribute["COLOR_0"].has_value())
			{
				NewPrimtive.Color_0 = Loader::s_Accessors[size_t(Attribute["COLOR_0"])];
			}

			pGroup.push_back(NewPrimtive);
		}

		return 0;
	}







};