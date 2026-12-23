#include "UtilityLensComponent.h"
#include "Camera/CameraComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Materials/MaterialInstanceDynamic.h"

UUtilityLensComponent::UUtilityLensComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickGroup = TG_PostUpdateWork;
}

void UUtilityLensComponent::BeginPlay()
{
    Super::BeginPlay();
    Camera = GetOwner()->FindComponentByClass<UCameraComponent>();
    if (!Camera || !LensMaterial) return;
    MID = UMaterialInstanceDynamic::Create(LensMaterial, this);
    Camera->PostProcessSettings.AddBlendable(MID, 1.0f); // this camera only
}

void UUtilityLensComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* Fn)
{
    Super::TickComponent(DeltaTime, TickType, Fn);
    if (!MID) return;
    float Aspect = Camera->AspectRatio;
    if (!Camera->bConstrainAspectRatio && GEngine && GEngine->GameViewport)
    {
        FVector2D Size;
        GEngine->GameViewport->GetViewportSize(Size);
        if (Size.Y > 0) Aspect = Size.X / Size.Y;
    }
    MID->SetScalarParameterValue(TEXT("HFovDeg"), Camera->FieldOfView);
    MID->SetScalarParameterValue(TEXT("Aspect"), Aspect);
    MID->SetScalarParameterValue(TEXT("Lambda"), Lambda);
    MID->SetScalarParameterValue(TEXT("Barrel"), Barrel);
    MID->SetScalarParameterValue(TEXT("Chroma"), Chroma);
    MID->SetScalarParameterValue(TEXT("Vignette"), Vignette);
    MID->SetScalarParameterValue(TEXT("Miniature"), Miniature);
    MID->SetScalarParameterValue(TEXT("FocusY"), FocusY);
    MID->SetScalarParameterValue(TEXT("FocusH"), FocusH);
}
