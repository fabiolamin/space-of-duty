#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputCoreTypes.h"
#include "Tools/PoolManagerComponent.h"
#include "PlayerSpaceship.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSpawnSignature);

UCLASS()
class SPACEOFDUTY_API APlayerSpaceship : public APawn
{
	GENERATED_BODY()

public:
	APlayerSpaceship();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Respawn();

	UPROPERTY(BlueprintAssignable)
	FOnSpawnSignature OnSpawn;

	UFUNCTION(BlueprintImplementableEvent, Category = "Spawn")
	void ReceiveOnSpawn();

	UFUNCTION(BlueprintImplementableEvent, Category = "Pause")
	void ReceiveOnPause();

	UFUNCTION(BlueprintImplementableEvent, Category = "Pause")
	void ReceiveOnScoreboardMenuEnabled();

	UFUNCTION(BlueprintImplementableEvent, Category = "Pause")
	void ReceiveOnScoreboardMenuDisabled();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:

	UPROPERTY(EditAnywhere, Category = "Health", meta = (AllowPrivateAccess = "true", ClampMin = "0.0"))
	float RespawnDelay = 5.0f;

	FTimerHandle RespawnTimerHandle;

	UPROPERTY()
	TArray<TObjectPtr<class UUserWidget>> HiddenWidgets;

	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = "true"))
	class UStaticMeshComponent* SpaceshipMesh;

	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* SpaceshipCamera;

	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* SpaceshipSpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Movement")
	class USpaceshipMovementComponent* SpaceshipMovementComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Weapon")
	class USpaceshipWeaponComponent* WeaponComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Targeting")
	class USpaceshipTargetingComponent* SpaceshipTargetingComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Camera")
	class USpaceshipCameraComponent* SpaceshipCameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Health")
	class USpaceshipHealthComponent* SpaceshipHealthComponent;

	UPROPERTY(EditAnywhere, Category = "Health|Debug", meta = (AllowPrivateAccess = "true"))
	FKey DebugTakeDamageKey = EKeys::K;

	UPROPERTY(EditAnywhere, Category = "Health|Debug", meta = (AllowPrivateAccess = "true"))
	FKey DebugHealKey = EKeys::H;

	UPROPERTY(EditAnywhere, Category = "Health|Debug", meta = (AllowPrivateAccess = "true"))
	float DebugHealthAmount = 10.0f;

	void DebugTakeDamage();
	void DebugHeal();

	UPROPERTY(EditAnywhere, Category = "Input", meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, Category = "Input", meta = (AllowPrivateAccess = "true"))
	class UInputAction* MovementAction;

	UPROPERTY(EditAnywhere, Category = "Input", meta = (AllowPrivateAccess = "true"))
	class UInputAction* BoostAction;

	UPROPERTY(EditAnywhere, Category = "Input", meta = (AllowPrivateAccess = "true"))
	class UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category = "Input", meta = (AllowPrivateAccess = "true"))
	class UInputAction* AimAction;

	UPROPERTY(EditAnywhere, Category = "Input", meta = (AllowPrivateAccess = "true"))
	class UInputAction* ShootAction;

	UPROPERTY(EditAnywhere, Category = "Input", meta = (AllowPrivateAccess = "true"))
	class UInputAction* PauseAction;

	UPROPERTY(EditAnywhere, Category = "Input", meta = (AllowPrivateAccess = "true"))
	class UInputAction* ScoreboardMenuAction;

	void Move(const struct FInputActionValue& Value);
	void Look(const struct FInputActionValue& Value);
	void Pause(const struct FInputActionValue& Value);
	void EnableScoreboardMenu(const struct FInputActionValue& Value);
	void DisableScoreboardMenu(const struct FInputActionValue& Value);

	void StartBoost(const struct FInputActionValue& Value);
	void StopBoost(const struct FInputActionValue& Value);

	UFUNCTION()
	void ResetSpaceshipBoost();

	void StartChargingMissile(const struct FInputActionValue& Value);
	void StopChargingMissile(const struct FInputActionValue& Value);

	void StartShoot(const struct FInputActionValue& Value);
	void StopShoot(const struct FInputActionValue& Value);

	void CheckSpaceshipBoosting(float DeltaTime);

	UFUNCTION()
	void OnPlayerDeath();
};
