// Copyright (C) 2026 RedCraft86. LGPL-3.0-only, see LICENSE file for details.

using System.IO;
using UnrealBuildTool;

public class ToroCore : ModuleRules
{
    public ToroCore(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PrivateIncludePaths.Add(Path.Combine(ModuleDirectory, "..", "ThirdParty"));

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
