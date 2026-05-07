
project "Xenon"
    kind "StaticLib"
    language "C++"
    cppdialect "C++17"

    targetdir ("%{wks.location}/bin/"..OutputDir.."/Xenon")
    objdir ("%{wks.location}/bin-obj/"..OutputDir.."/Xenon")

    files
    {
        "./**.h",
        "./**.cpp"
    }
    includedirs 
    {
        "./",
        "./3rdParty/"
    }


