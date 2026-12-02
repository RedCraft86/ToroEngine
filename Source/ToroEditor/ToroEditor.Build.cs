// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

using UnrealBuildTool;

public class ToroEditor : ModuleRules
{
    public ToroEditor(ReadOnlyTargetRules Target) : base(Target)
    {
	    PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange([
	        "Core",
	        "CoreUObject",
	        "Engine",
	        "Slate",
	        "SlateCore",
	        "Projects",
	        "UnrealEd",
	        "Settings",
	        "ToolMenus",
	        "LevelEditor",
	        "PropertyEditor",
	        "EditorFramework",
	        "AssetDefinition",
	        "DeveloperSettings",
	        "StructUtilsEditor",
	        "GameplayTagsEditor",
	        "ToroCore",
	        "ToroSystems",
	        "AsyncMessageSystem"
        ]);
    }
}
