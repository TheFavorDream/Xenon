#include <iostream>



//#define XE_LOG_ERROR_IMPL(x) cout << "Error:" << x << '\n';

#include "Xenon.h"


int main(int argc, char** arvg)
{

	Xenon::Model model = Xenon::Loader::Load("Resource\\Hall\\scene.gltf");
	//Xenon::Model model = Xenon::Loader::Load("Resource\\TestScene.glb");



	for (auto& scene : model)
	{
		for (auto& node : scene)
		{
			std::cout << node.Name << '\n';
		}
	}
	
	std::cout << model.Generator() << '\n';
	std::cout << model.Version()   << '\n';

	std::cin.get();

	return 0;
}