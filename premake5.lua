workspace "Xenon"

    configurations { "Debug", "Release",  "Distrib" }
    platforms {"x64"}
    architecture "x86_64"
    
    OutputDir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"


    startproject "Xenon_Test"

    filter {"system:windows"}
        defines {"WINDOWS"}

    filter {"configurations:Debug"}
        defines {"DEBUG"}
        buildoptions {"/MTd"}

    filter {"configurations:Release"}
        defines {"RELEASE"}
        --optimize "on"
        symbols "off"
        buildoptions {"/MTd"}
        runtime "Release"

    filter {"configurations:Distrib"}
        defines {"DIST"}
        optimize "on"
        symbols "off"
        buildoptions {"/MT"}
        runtime "Release"



    project "Xenon"
        location "./src/"
        kind "StaticLib"
        language "C++"
        cppdialect "C++17"

        targetdir ("%{wks.location}/bin/"..OutputDir.."/Xenon")
        objdir ("%{wks.location}/bin-obj/"..OutputDir.."/Xenon")

        files
        {
            "./src/**.h",
            "./src/**.cpp"
        }
        includedirs 
        {
            "./src/",
            "./src/3rdParty/"
        }

        libdirs
        {
            "./src/3rdParty/Hydrofiler"
        }


    project "Xenon_Test"
        location "./tests/"
        kind "ConsoleApp"
        language "C++"
        cppdialect "C++17"

        targetdir ("%{wks.location}/bin/"..OutputDir.."/Xenon_TEST")
        objdir ("%{wks.location}/bin-obj/"..OutputDir.."/Xenon_TEST")

        files{
            "./tests/**.cpp",
            "./tests/**.h"
        }

        includedirs{
            "./src/",
            "./tests/"
        }


        links{"Xenon"}



