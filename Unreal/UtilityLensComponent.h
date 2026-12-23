// Add to any actor that has a CameraComponent or CineCameraComponent.
// Replace YOURGAME_API with your module's macro.
#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UtilityLensComponent.generated.h"

class UCameraComponent;
class UMaterialInterface;
class UMaterialInstanceDynamic;

UCLASS(ClassGroup=(Camera), meta=(BlueprintSpawnableComponent))
class YOURGAME_API UUtilityLensComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UUtilityLensComponent();
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* Fn) override;

    UPROPERTY(EditAnywhere, Category="Lens") TObjectPtr<UMaterialInterface> LensMaterial;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lens", meta=(ClampMin=0, ClampMax=1)) float Lambda = 0.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lens") float Barrel = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lens") float Chroma = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lens") float Vignette = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lens") float Miniature = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lens") float FocusY = 0.55f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lens") float FocusH = 0.12f;

private:
    UPROPERTY(Transient) TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> MID;
};
