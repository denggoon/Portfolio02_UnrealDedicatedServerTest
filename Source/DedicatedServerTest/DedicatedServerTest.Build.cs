// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class DedicatedServerTest : ModuleRules
{
	public DedicatedServerTest(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "UMG",
            "GameplayTasks",
            "GameplayAbilities",
            "GameplayTags",
            "LevelSequence",
            "CinematicCamera",
            "ActorSequence",
            "MovieScene",
            "EnhancedInput",
            "PhysicsControl",
            "PhysicsCore"
        });

        PublicIncludePaths.AddRange(new string[] { "DedicatedServerTest" });

        //Uncomment if you are using Slate UI
        PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        PrivateDependencyModuleNames.AddRange(new string[] { "GameplayAbilities", "GameplayTags", "GameplayTasks" });
        

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
    }
}
