// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UEC1 : ModuleRules
{
	public UEC1(ReadOnlyTargetRules Target) : base(Target)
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
			"UEC1",
			"UEC1/Variant_Platforming",
			"UEC1/Variant_Platforming/Animation",
			"UEC1/Variant_Combat",
			"UEC1/Variant_Combat/AI",
			"UEC1/Variant_Combat/Animation",
			"UEC1/Variant_Combat/Gameplay",
			"UEC1/Variant_Combat/Interfaces",
			"UEC1/Variant_Combat/UI",
			"UEC1/Variant_SideScrolling",
			"UEC1/Variant_SideScrolling/AI",
			"UEC1/Variant_SideScrolling/Gameplay",
			"UEC1/Variant_SideScrolling/Interfaces",
			"UEC1/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
