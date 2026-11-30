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
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"BlueCommando",
			"BlueCommando/Variant_Platforming",
			"BlueCommando/Variant_Platforming/Animation",
			"BlueCommando/Variant_Combat",
			"BlueCommando/Variant_Combat/AI",
			"BlueCommando/Variant_Combat/Animation",
			"BlueCommando/Variant_Combat/Gameplay",
			"BlueCommando/Variant_Combat/Interfaces",
			"BlueCommando/Variant_Combat/UI",
			"BlueCommando/Variant_SideScrolling",
			"BlueCommando/Variant_SideScrolling/AI",
			"BlueCommando/Variant_SideScrolling/Gameplay",
			"BlueCommando/Variant_SideScrolling/Interfaces",
			"BlueCommando/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
