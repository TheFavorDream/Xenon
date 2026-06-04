#include <iostream>


//#define XE_SHUTUP
#include "Xenon.h"
#include "Loader.h"

#include <stack>


int main(int argc, char** arvg)
{

	Xenon::Model model = Xenon::Loader::Load("Resource\\sponza\\scene.gltf");
	//Xenon::Model model = Xenon::Loader::Load("Resource\\TestScene.glb");

	while (LogCount())
	{
		std::cout << GetLog().Message << '\n';
	}

	std::stack<Xenon::Node> nodes;

	Xenon::Scene scene = model[0];
	for (auto& node : scene)
	{
		nodes.push(node);
	}

	while (!nodes.empty())
	{

		Xenon::Node current = nodes.top();
		nodes.pop();

		for (uint64_t i = 0; i < current.GetDepth(); ++i)
			std::cout << "   ";
		if (!current.IsMeshEmpty())
		{
			std::cout << '#';
		}

		std::cout  << current.GetName() << '\n';

		for (auto& child : current)
		{
			nodes.push(child);
		}
	}


	std::cin.get();
	model.Free();

	return 0;
}