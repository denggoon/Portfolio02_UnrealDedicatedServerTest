// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;
using System.Collections.Generic;

public class DedicatedServerTestServerTarget : TargetRules
{
	public DedicatedServerTestServerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Server;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_2;

        // 빌드해야 하는 모듈을 선언한다.
        ExtraModuleNames.AddRange(new string[] {
			"DedicatedServerTest",
		});
	}
}
