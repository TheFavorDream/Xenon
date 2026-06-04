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
        buildoptions {"/MDd"}

    filter {"configurations:Release"}
        defines {"RELEASE"}
        optimize "on"
        symbols "off"
        buildoptions {"/MD"}
        runtime "Release"

    filter {"configurations:Distrib"}
        defines {"DIST"}
        optimize "on"
        symbols "off"
        buildoptions {"/MD"}
        runtime "Release"



    project "Xenon"
        location "./xenon/"
        kind "StaticLib"
        language "C++"
        cppdialect "C++17"

        targetdir ("%{wks.location}/bin/"..OutputDir.."/Xenon")
        objdir ("%{wks.location}/bin-obj/"..OutputDir.."/Xenon")

        files
        {
            "./xenon/include/**.h",
            "./xenon/src/**.cpp"

        }
        includedirs 
        {
            "./xenon/include/",
            "./xenon/3rdParty/"
        }

        links{"SimdJson"}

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
            "./xenon/include/",
            "./tests/"
        }


        links{"Xenon"}
    
    project "SimdJson"
        location "./xenon/3rdParty/SimdJson/"
        cppdialect "C++17"
        language "C++"
        kind "StaticLib"

        targetdir ("%{wks.location}/bin/"..OutputDir.."/SimdJson")
        objdir ("%{wks.location}/bin-obj/"..OutputDir.."/SimdJson")

        files
        {
            "./xenon/3rdParty/SimdJson/**.h",
            "./xenon/3rdParty/SimdJson/**.cpp"
        }




