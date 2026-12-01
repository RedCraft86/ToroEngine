// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

using UnrealBuildTool;

public class ToroCore : ModuleRules
{
    public ToroCore(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange([
	        "Core",
	        "CoreUObject",
	        "Engine",
	        "Slate",
	        "SlateCore",
	        "UMG",
	        "GameplayTags",
	        "DeveloperSettings"
        ]);

        if (Target.Type == TargetType.Editor)
        {
	        PrivateDependencyModuleNames.AddRange([
		        "UnrealEd"
	        ]);
        }
    }
}