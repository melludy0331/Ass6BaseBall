// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Ass6BaseBall : ModuleRules
{
	public Ass6BaseBall(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput","UMG" });
	}
}
