#include <iostream>
#include <exception>

#include "Renderer/Renderer.h"

int main()
{
	try
	{
		Window window(1920, 1080, "CPU Ray Tracer");
		Renderer renderer(window, RenderSetting{}, Scene{}, Camera{});

		while (!window.ShouldClose())
		{
			window.PollEvents();

			if (window.IsMinimized())
			{
				window.WaitEvents();
				continue;
			}

			renderer.DrawFrame();
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << "\n";
		return EXIT_FAILURE;
	}
}