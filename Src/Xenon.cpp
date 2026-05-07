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

	Scene Load(const std::string&  pPath, LoadFlags_ pFlags)
	{

		std::ifstream SourceFile(pPath, std::ios::binary);
		if (!SourceFile.is_open())
		{
			XE_ERROR("Cannot Open the file");
			return Scene(); //Empty Scene
		}

		//Retrive the size:
		SourceFile.seekg(0, SourceFile.end);
		size_t SizeInBytes = SourceFile.tellg();
		SourceFile.seekg(0, SourceFile.beg);


		std::string Data;
		Data.resize(SizeInBytes);
		SourceFile.read(&Data[0], SizeInBytes);

		SourceFile.close();

		switch (Scene::RetriveFileFormat(pPath))
		{
		case FORMAT_GLTF:
			return LoadGLTF(std::move(Data), pFlags);
		case FORMAT_GLB:
			return LoadGLB(std::move(Data),  pFlags);
		}

		return Scene();
	}


	Scene LoadGLTF(std::string pData, LoadFlags_ pFlags)
	{
		auto Json = simdjson::padded_string(pData);
		simdjson::ondemand::document Gltf = simdjson::ondemand::parser::get_parser().iterate(Json);


		Scene scene;


		//Retriving Asset
		//scene.GeneratorName = std::string_view(Gltf["asset"]["generator"]); 
		scene.CopyRight     = std::string_view(Gltf["asset"]["copyright"]);


		return scene;
	}

	Scene LoadGLB(std::string pData, LoadFlags_ pFlags)
	{
		return Scene();

	}



/*


	Scene Implementation

*/

	FILE_FORMAT Scene::RetriveFileFormat(const std::string& pPath)
	{
		std::string Extension = pPath.substr(pPath.find_last_of("."));
		if (Extension == ".gltf")
			return FORMAT_GLTF;
		else if (Extension == ".glb")
			return FORMAT_GLB;
		return FORMAT_INVALID;
	}

};


