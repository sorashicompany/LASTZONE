using UnrealBuildTool;

public class LASTZONEEditorTarget : TargetRules
{
    public LASTZONEEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V7;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
        ExtraModuleNames.Add("LASTZONE");
    }
}
