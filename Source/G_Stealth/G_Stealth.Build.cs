// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class G_Stealth : ModuleRules
{
	public G_Stealth(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput", 
			"Lab_Character", 
			"Lab_Statefull",
            "Lab_Interaction",
            "AIModule", 
			"UMG" });

		PrivateDependencyModuleNames.AddRange(new string[] {
            "UnrealEd", // Required for editor-only functionality
            "ComponentVisualizers"
        });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
