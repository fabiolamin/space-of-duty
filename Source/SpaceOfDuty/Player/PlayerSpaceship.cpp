#include "Player/PlayerSpaceship.h"
#include "Components/SpaceshipMovementComponent.h"
#include "Components/SpaceshipWeaponComponent.h"
#include "Components/SpaceshipTargetingComponent.h"
#include "Components/SpaceshipCameraComponent.h"
#include "Components/SpaceshipHealthComponent.h"
#include <InputTriggers.h>
#include "EnhancedInputComponent.h" 
#include "Camera/CameraComponent.h" 
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Combat/MissileSpaceshipProjectile.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"

APlayerSpaceship::APlayerSpaceship()
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	SpaceshipSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpaceshipSpringArm->SetupAttachment(RootComponent);

	SpaceshipSpringArm->bUsePawnControlRotation = false;
	SpaceshipSpringArm->bInheritPitch = true;
	SpaceshipSpringArm->bInheritYaw = true;
	SpaceshipSpringArm->bInheritRoll = false;

	SpaceshipSpringArm->bEnableCameraLag = true;

	SpaceshipCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	SpaceshipCamera->SetupAttachment(SpaceshipSpringArm);
	SpaceshipCamera->bUsePawnControlRotation = false;

	SpaceshipMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShipMesh"));
	SpaceshipMesh->SetupAttachment(RootComponent);

	SpaceshipMovementComponent = CreateDefaultSubobject<USpaceshipMovementComponent>(TEXT("SpaceshipMovementComponent"));
	WeaponComponent = CreateDefaultSubobject<USpaceshipWeaponComponent>(TEXT("WeaponComponent"));
	WeaponComponent->SetupAttachment(SpaceshipMesh);
	SpaceshipTargetingComponent = CreateDefaultSubobject<USpaceshipTargetingComponent>(TEXT("SpaceshipTargetingComponent"));
	SpaceshipCameraComponent = CreateDefaultSubobject<USpaceshipCameraComponent>(TEXT("SpaceshipCameraComponent"));
	SpaceshipHealthComponent = CreateDefaultSubobject<USpaceshipHealthComponent>(TEXT("SpaceshipHealthComponent"));
}

void APlayerSpaceship::BeginPlay()
{
	Super::BeginPlay();

	if (SpaceshipMovementComponent)
	{
		SpaceshipMovementComponent->Initialize(SpaceshipMesh);
		SpaceshipMovementComponent->OnBoostStopped.AddUniqueDynamic(this, &APlayerSpaceship::ResetSpaceshipBoost);
	}

	if (WeaponComponent && SpaceshipTargetingComponent)
	{
		WeaponComponent->Initialize(SpaceshipCamera, SpaceshipMovementComponent, SpaceshipTargetingComponent);
	}

	if (SpaceshipCameraComponent)
	{
		SpaceshipCameraComponent->Initialize(SpaceshipCamera);
	}

	if (SpaceshipHealthComponent && SpaceshipCameraComponent)
	{
		SpaceshipHealthComponent->OnTakeDamage.AddUniqueDynamic(SpaceshipCameraComponent, &USpaceshipCameraComponent::OnPlayerDamaged);
		SpaceshipHealthComponent->OnDeath.AddUniqueDynamic(this, &APlayerSpaceship::OnPlayerDeath);
	}
}

void APlayerSpaceship::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	SetActorTickEnabled(false);

	GetWorldTimerManager().ClearTimer(RespawnTimerHandle);

	if (SpaceshipMovementComponent)
	{
		SpaceshipMovementComponent->OnBoostStopped.RemoveDynamic(this, &APlayerSpaceship::ResetSpaceshipBoost);
	}

	if (SpaceshipHealthComponent && SpaceshipCameraComponent)
	{
		SpaceshipHealthComponent->OnTakeDamage.RemoveDynamic(SpaceshipCameraComponent, &USpaceshipCameraComponent::OnPlayerDamaged);
		SpaceshipHealthComponent->OnDeath.RemoveDynamic(this, &APlayerSpaceship::OnPlayerDeath);
	}

	Super::EndPlay(EndPlayReason);
}

void APlayerSpaceship::Move(const FInputActionValue& Value)
{
	if (SpaceshipMovementComponent)
	{
		SpaceshipMovementComponent->Accelerate(Value.Get<FVector2D>());
	}
}

void APlayerSpaceship::Pause(const FInputActionValue& Value)
{
	ReceiveOnPause();
}

void APlayerSpaceship::EnableScoreboardMenu(const FInputActionValue& Value)
{
	ReceiveOnScoreboardMenuEnabled();
}

void APlayerSpaceship::DisableScoreboardMenu(const FInputActionValue& Value)
{
	ReceiveOnScoreboardMenuDisabled();
}

void APlayerSpaceship::Look(const FInputActionValue& Value)
{
	if (SpaceshipMovementComponent)
	{
		SpaceshipMovementComponent->Look(Value.Get<FVector2D>());
	}
}

void APlayerSpaceship::StartBoost(const FInputActionValue& Value)
{
	if( !SpaceshipMovementComponent || SpaceshipMovementComponent->GetBoostAmount() <= 0.f || !SpaceshipCameraComponent)
	{
		return;
	}

	SpaceshipCameraComponent->StartBoostEffects(SpaceshipMovementComponent->GetSpaceshipBoostInterpSpeed());
	SpaceshipMovementComponent->StartBoost();
}

void APlayerSpaceship::StopBoost(const FInputActionValue& Value)
{
	if(SpaceshipMovementComponent)
	{
		SpaceshipMovementComponent->StopBoost();
	}

	ResetSpaceshipBoost();
}

void APlayerSpaceship::ResetSpaceshipBoost()
{
	if (!SpaceshipMovementComponent || IsActorBeingDestroyed())
	{
		return;
	}

	if (SpaceshipCameraComponent)
	{
		SpaceshipCameraComponent->StopBoostEffects(SpaceshipMovementComponent->GetSpaceshipBoostInterpSpeed());
	}
}

void APlayerSpaceship::StartChargingMissile(const FInputActionValue& Value)
{
	if (WeaponComponent)
	{
		WeaponComponent->StartChargingMissile();
	}
}

void APlayerSpaceship::StopChargingMissile(const FInputActionValue& Value)
{
	if (WeaponComponent)
	{
		WeaponComponent->StopChargingMissile();
	}
}

void APlayerSpaceship::StartShoot(const FInputActionValue& Value)
{
	if (WeaponComponent)
	{
		WeaponComponent->StartShoot();
	}
}

void APlayerSpaceship::StopShoot(const FInputActionValue& Value)
{
	if (WeaponComponent)
	{
		WeaponComponent->StopShoot();
	}
}

void APlayerSpaceship::OnPlayerDeath()
{
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);

	TArray<UUserWidget*> Widgets;
	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(this, Widgets, UUserWidget::StaticClass(), true);

	for (UUserWidget* Widget : Widgets)
	{
		Widget->RemoveFromParent();
		HiddenWidgets.Add(Widget);
	}

	SetActorTickEnabled(false);

	for (UActorComponent* Component : GetComponents())
	{
		if (Component)
		{
			Component->SetComponentTickEnabled(false);
		}
	}

	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		DisableInput(PlayerController);
	}

	GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &APlayerSpaceship::Respawn, RespawnDelay, false);
}

void APlayerSpaceship::Respawn()
{
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
	SetActorTickEnabled(true);

	for (UUserWidget* Widget : HiddenWidgets)
	{
		if (IsValid(Widget))
		{
			Widget->AddToViewport();
		}
	}

	HiddenWidgets.Empty();

	for (UActorComponent* Component : GetComponents())
	{
		if (Component)
		{
			Component->SetComponentTickEnabled(true);
		}
	}

	if (SpaceshipHealthComponent)
	{
		SpaceshipHealthComponent->ResetHealth();
	}

	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		EnableInput(PlayerController);
	}

	OnSpawn.Broadcast();
	ReceiveOnSpawn();
}

void APlayerSpaceship::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsActorBeingDestroyed())
	{
		return;
	}

	if (SpaceshipMovementComponent && IsValid(SpaceshipCameraComponent))
	{
		SpaceshipCameraComponent->UpdateBoostShake(SpaceshipMovementComponent->IsSpaceshipBoosting(), SpaceshipMovementComponent->GetCurrentBoostSpeedRatio());
	}
}

void APlayerSpaceship::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MovementAction, ETriggerEvent::Triggered, this, &APlayerSpaceship::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerSpaceship::Look);

		EnhancedInputComponent->BindAction(BoostAction, ETriggerEvent::Started, this, &APlayerSpaceship::StartBoost);
		EnhancedInputComponent->BindAction(BoostAction, ETriggerEvent::Completed, this, &APlayerSpaceship::StopBoost);

		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &APlayerSpaceship::StartChargingMissile);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &APlayerSpaceship::StopChargingMissile);

		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Started, this, &APlayerSpaceship::StartShoot);
		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Completed, this, &APlayerSpaceship::StopShoot);

		EnhancedInputComponent->BindAction(ScoreboardMenuAction, ETriggerEvent::Started, this, &APlayerSpaceship::EnableScoreboardMenu);
		EnhancedInputComponent->BindAction(ScoreboardMenuAction, ETriggerEvent::Completed, this, &APlayerSpaceship::DisableScoreboardMenu);
		EnhancedInputComponent->BindAction(ScoreboardMenuAction, ETriggerEvent::Canceled, this, &APlayerSpaceship::DisableScoreboardMenu);

		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Started, this, &APlayerSpaceship::Pause);

		PlayerInputComponent->BindKey(DebugTakeDamageKey, IE_Pressed, this, &APlayerSpaceship::DebugTakeDamage);
		PlayerInputComponent->BindKey(DebugHealKey, IE_Pressed, this, &APlayerSpaceship::DebugHeal);
	}
}

void APlayerSpaceship::DebugTakeDamage()
{
	if (SpaceshipHealthComponent)
	{
		SpaceshipHealthComponent->TakeDamage(DebugHealthAmount);
	}
}

void APlayerSpaceship::DebugHeal()
{
	if (SpaceshipHealthComponent)
	{
		SpaceshipHealthComponent->Heal(DebugHealthAmount);
	}
}

