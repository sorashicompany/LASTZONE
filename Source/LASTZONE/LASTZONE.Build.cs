using UnrealBuildTool;
public class LASTZONE : ModuleRules
{
    public LASTZONE(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "AIModule",
            "NavigationSystem",
            "GameplayStateTreeModule",
            "StateTreeModule",
            "UMG",
            "Slate",
            "SlateCore"
        });
    }
}