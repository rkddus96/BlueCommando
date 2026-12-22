// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class BlueCommando : ModuleRules
{
	public BlueCommando(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"AnimGraphRuntime"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
            "BlueCommando",
			"BlueCommando/DefaultSource",
			"BlueCommando/DefaultSource/Variant_Platforming",
			"BlueCommando/DefaultSource/Variant_Platforming/Animation",
			"BlueCommando/DefaultSource/Variant_Combat",
			"BlueCommando/DefaultSource/Variant_Combat/AI",
			"BlueCommando/DefaultSource/Variant_Combat/Animation",
			"BlueCommando/DefaultSource/Variant_Combat/Gameplay",
			"BlueCommando/DefaultSource/Variant_Combat/Interfaces",
			"BlueCommando/DefaultSource/Variant_Combat/UI",
			"BlueCommando/DefaultSource/Variant_SideScrolling",
			"BlueCommando/DefaultSource/Variant_SideScrolling/AI",
			"BlueCommando/DefaultSource/Variant_SideScrolling/Gameplay",
			"BlueCommando/DefaultSource/Variant_SideScrolling/Interfaces",
			"BlueCommando/DefaultSource/Variant_SideScrolling/UI"
        });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
