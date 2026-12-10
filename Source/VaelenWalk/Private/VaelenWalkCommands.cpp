// VAELEN - VaelenWalk
// Phase 19 task 19.06: two console commands - the walk begun, and the ground probed.
//
// Vaelen.Walk <size> <years>: begins AELVOR with the daily cadence (a walk is
// what that cadence is for, 15.10), spawns the land and the sky, builds the
// ground around the played region, aims the sun at the life's hour, and puts
// the walker on the played region's centroid tile. Prints the terrain line
// of that region - the bytes `VaelenAtlas --size S --years Y --scene-terrain R`
// prints - the climate line (the bytes the Atlas prints), and the sky line.
//
// Vaelen.Probe N [biasMm]: N line traces against the builder's HeightAt, the
// widest gap and the misses. With a bias every trace is offset, and the gap
// must show it: a probe that cannot fail is not a probe (ADR-0149).
//
// Nothing here turns the day or means a verb: those are the controller's and
// the subsystem's, and the fence refuses the words (check_ui_fence.py).
//
// STATUS: UNVERIFIED (engine) since 23.03 (2026-10-01; 23.02 the wood's line): Vaelen.Look is parsed against
// Tools/EngineShim and not yet built - sitting S5 builds it. Build b1001 (d96a418) compiled the file as it stood before
// (Vaelen.Walk, Vaelen.Probe, Vaelen.Scene), and Vaelen.Scene ran on the owner's machine.
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"
#include "Vaelen/Scene/Fence.h"
#include "Vaelen/Scene/Flora.h"
#include "Vaelen/Scene/Layout.h"
#include "Vaelen/Scene/Sky.h"
#include "Vaelen/Scene/Terrain.h"
#include "Vaelen/Scene/Town.h"
#include "VaelenLand.h"
#include "VaelenScenery.h"
#include "VaelenSky.h"
#include "VaelenWalkController.h"
#include "VaelenWalker.h"
#include "VaelenWorldSubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogVaelenWalk, Log, All);

namespace
{
	UVaelenWorldSubsystem* Held(UWorld* From)
	{
		if (From == nullptr || From->GetGameInstance() == nullptr)
		{
			return nullptr;
		}
		return From->GetGameInstance()->GetSubsystem<UVaelenWorldSubsystem>();
	}

	int32 NumberAt(const TArray<FString>& Args, int32 Which, int32 OrElse)
	{
		return Args.Num() > Which ? FCString::Atoi(*Args[Which]) : OrElse;
	}

	/// The row of the played region's centroid, where the sun is measured,
	/// and whether the equator lies at +Y of it.
	uint32 CentroidRow(const UVaelenWorldSubsystem& World, bool& bEquatorIsPlusY)
	{
		const Vaelen::View::LifeView& Life = World.Life();
		const Vaelen::Scene::Ground& G = World.Scene();
		uint32 Row = G.Height / 2u;
		for (const Vaelen::View::RegionView& R : World.World().Regions)
		{
			if (R.Index == (Life.Region != 0u ? Life.Region : 1u) && G.Width != 0u)
			{
				Row = R.CentroidTile / G.Width;
				break;
			}
		}
		bEquatorIsPlusY = 2u * Row < G.Height;
		return Row;
	}

	/// The land and the sky of this level, spawned by Vaelen.Walk; null before
	/// it - and null for no world at all, tested BEFORE the iterator: the
	/// engine's TActorIterator asserts on a null world in its constructor
	/// (the shim audit of 2026-09-27), and a console command can be run with
	/// none.
	AVaelenLand* LandOf(UWorld* World_)
	{
		if (World_ == nullptr)
		{
			return nullptr;
		}
		for (TActorIterator<AVaelenLand> It(World_); It; ++It)
		{
			return *It;
		}
		return nullptr;
	}

	void Walk(const TArray<FString>& Args, UWorld* World_)
	{
		UVaelenWorldSubsystem* World = Held(World_);
		if (World == nullptr)
		{
			return;
		}
		// 22.01: a world already begun - by Vaelen.Load, which is the title
		// page's Continue (`Vaelen.Load <save>` then `Vaelen.Walk`), or by a
		// Vaelen.Play typed before - is walked as it is; the walk loads
		// nothing itself. Otherwise one is begun, as before.
		int32 Size = NumberAt(Args, 0, 128);
		const int32 Years = NumberAt(Args, 1, 120);
		if (World->Begun())
		{
			if (LandOf(World_) != nullptr)
			{
				UE_LOG(LogVaelenWalk, Warning, TEXT("LogVaelenWalk: this world is walked already"));
				return;
			}
			Size = World->Size();
			if (Args.Num() > 0)
			{
				// Typed arguments cannot begin a second world; say so rather
				// than walk a 128 someone asked for as 64.
				UE_LOG(LogVaelenWalk, Warning,
					   TEXT("LogVaelenWalk: the world is begun already (AELVOR %d); the typed %s %d are ignored"), Size,
					   *Args[0], Years);
			}
			UE_LOG(LogVaelenWalk, Log, TEXT("LogVaelenWalk: walking the world already begun (AELVOR %d)"), Size);
		}
		else if (!World->Begin(Size, Years, true))
		{
			UE_LOG(LogVaelenWalk, Warning,
				   TEXT("LogVaelenWalk: no world begun (one per host, and the map must generate)"));
			return;
		}
		const Vaelen::View::LifeView& Life = World->Life();
		const Vaelen::Scene::Ground& G = World->Scene();
		if (Life.Region == 0u)
		{
			// Nobody taken up (the world had nobody to take, or the save
			// carried no tape): there is no region to build the ground
			// around, and AVaelenLand::Build refuses 0 (the review of 2026-09-27).
			UE_LOG(LogVaelenWalk, Warning,
				   TEXT("LogVaelenWalk: nobody is played (life region 0): no ground to walk - Vaelen.TakeUp first"));
			return;
		}
		AVaelenLand* Land = World_->SpawnActor<AVaelenLand>();
		AVaelenSky* Sky = World_->SpawnActor<AVaelenSky>();
		AVaelenScenery* Scenery = World_->SpawnActor<AVaelenScenery>();
		if (Land == nullptr || Sky == nullptr || Scenery == nullptr || !Land->Build(G, World->Climate(), Life.Region))
		{
			UE_LOG(LogVaelenWalk, Warning, TEXT("LogVaelenWalk: the ground could not be built"));
			return;
		}
		// The land repaints and re-aims the sky, the scenery redraws the
		// layout, after every retaking of the views; AddUObject, so the
		// bindings die with the actors. The fence walls and the water once.
		const int32 Walled = Land->BuildFenceWalls(G, Life.Region);
		Scenery->DrawWater(G);
		if (!Scenery->Draw(G, World->Layout(), World->Town()))
		{
			UE_LOG(LogVaelenWalk, Warning,
				   TEXT("LogVaelenWalk: a basic shape was not found; the scenery is not drawn"));
		}
		Scenery->DrawFlora(World->Wood()); // 23.02: the wood, said by Vaelen.Scene
		World->OnViewsTaken.AddUObject(Land, &AVaelenLand::OnViewsTaken);
		World->OnViewsTaken.AddUObject(Scenery, &AVaelenScenery::OnViewsTaken);
		Land->OnViewsTaken();
		UE_LOG(LogVaelenWalk, Log, TEXT("LogVaelenWalk: fence of region %u walled along %d edges"),
			   static_cast<unsigned>(Life.Region), Walled);

		// The walker on the played region's centroid tile - or the nearest
		// walkable tile of the region when the centroid is a lake (19.11b:
		// PlaceAfterDay's rule, the one Run.Walk proves) - standing.
		if (APlayerController* Controller = World_->GetFirstPlayerController())
		{
			// The pawn spawned at the origin over no floor, and fell: past the
			// world's KillZ (minutes) the engine destroyed it. Spawn it again
			// where the game's start would (19.11b).
			if (Controller->GetPawn() == nullptr)
			{
				if (AGameModeBase* Mode = World_->GetAuthGameMode())
				{
					Mode->RestartPlayer(Controller);
				}
			}
			AVaelenWalker* Walker = Cast<AVaelenWalker>(Controller->GetPawn());
			if (Walker == nullptr)
			{
				UE_LOG(LogVaelenWalk, Warning,
					   TEXT("LogVaelenWalk: no walker to place (is the game mode VaelenWalkGameMode?)"));
			}
			else
			{
				uint32 Tile = 0;
				for (const Vaelen::View::RegionView& R : World->World().Regions)
				{
					if (R.Index == Life.Region)
					{
						Tile = R.CentroidTile;
						break;
					}
				}
				Vaelen::int64 X = 0, Y = 0;
				Vaelen::Scene::PointOfTile(G, Tile, X, Y);
				Vaelen::Scene::PlaceAfterDay(G, Life.Region, X, Y);
				Vaelen::Scene::TileOfPoint(G, X, Y, Tile);
				const double Z = static_cast<double>(Vaelen::Scene::HeightAt(G, X, Y)) +
								 static_cast<double>(Walker->StandingHalfHeight()) + VaelenWalkBody::ClearanceCm;
				Walker->SetActorLocation(FVector(static_cast<double>(X), static_cast<double>(Y), Z));
				// Whatever speed the fall gave it stays in the void: the body
				// stands on the ground it was put on.
				if (UCharacterMovementComponent* Movement = Walker->GetCharacterMovement())
				{
					Movement->StopMovementImmediately();
				}
				UE_LOG(LogVaelenWalk, Log, TEXT("LogVaelenWalk: walker on tile %u of region %u at (%lld, %lld, %.0f)"),
					   static_cast<unsigned>(Tile), static_cast<unsigned>(Life.Region), static_cast<long long>(X),
					   static_cast<long long>(Y), Z);
			}
		}

		// The three lines a sitting brings back, in the bytes the Atlas prints.
		char Line[Vaelen::Scene::TerrainLineBytes];
		if (Land->TerrainLine(static_cast<uint32>(Size), World->Seed(), Line, Vaelen::Scene::TerrainLineBytes) != 0u)
		{
			UE_LOG(LogVaelenWalk, Log, TEXT("%s"), ANSI_TO_TCHAR(Line));
		}
		UE_LOG(LogVaelenWalk, Log, TEXT("%s"), *World->ClimateLine());
		bool bEquatorIsPlusY = true;
		const uint32 Row = CentroidRow(*World, bEquatorIsPlusY);
		const Vaelen::Scene::SkyStats Sky_ = Vaelen::Scene::MeasureSky(G, World->Climate(), Life, Row);
		char SkyText[Vaelen::Scene::SkyLineBytes];
		if (Vaelen::Scene::SkyLine(static_cast<uint32>(Size), World->Seed(), World->Climate().Day + 1u, Sky_, SkyText,
								   Vaelen::Scene::SkyLineBytes) != 0u)
		{
			UE_LOG(LogVaelenWalk, Log, TEXT("%s"), ANSI_TO_TCHAR(SkyText));
		}
	}

	void Probe(const TArray<FString>& Args, UWorld* World_)
	{
		UVaelenWorldSubsystem* World = Held(World_);
		AVaelenLand* Land = LandOf(World_);
		if (World == nullptr || Land == nullptr)
		{
			UE_LOG(LogVaelenWalk, Warning, TEXT("LogVaelenWalk: no land to probe (Vaelen.Walk first)"));
			return;
		}
		const int32 N = NumberAt(Args, 0, 64);
		const int32 BiasMm = NumberAt(Args, 1, 0);
		double MaxCm = 0.0;
		int32 Misses = 0;
		const int32 Made = Land->Probe(World->Scene(), N, static_cast<double>(BiasMm) / 10.0, MaxCm, Misses);
		UE_LOG(LogVaelenWalk, Log,
			   TEXT("LogVaelenWalk: probe %d of region %u, bias %d mm: max |trace-builder| %.1f cm, misses %d"), Made,
			   static_cast<unsigned>(Land->BuiltFor()), BiasMm, MaxCm, Misses);
	}

	AVaelenScenery* SceneryOf(UWorld* World_)
	{
		if (World_ == nullptr)
		{
			return nullptr;
		}
		for (TActorIterator<AVaelenScenery> It(World_); It; ++It)
		{
			return *It;
		}
		return nullptr;
	}

	/// The three LogVaelenScene lines of the world as it stands - the bytes
	/// `VaelenAtlas --replay <stream> --scene` prints for the same world on
	/// the same day - and what the scenery has drawn of the layout.
	void Scene(const TArray<FString>& Args, UWorld* World_)
	{
		(void)Args;
		UVaelenWorldSubsystem* World = Held(World_);
		AVaelenLand* Land = LandOf(World_);
		AVaelenScenery* Scenery = SceneryOf(World_);
		if (World == nullptr || !World->Begun() || Land == nullptr)
		{
			UE_LOG(LogVaelenWalk, Warning, TEXT("LogVaelenWalk: no scene (Vaelen.Walk first)"));
			return;
		}
		const uint32 Size = static_cast<uint32>(World->Size());
		{
			// The played region's line (the near chunks, as Vaelen.Walk prints
			// it) AND the whole ground's: `--replay --scene` prints the latter,
			// region "all", and the two could never be the same line (19.11b).
			char Line[Vaelen::Scene::TerrainLineBytes];
			if (Land->TerrainLine(Size, World->Seed(), Line, Vaelen::Scene::TerrainLineBytes) != 0u)
			{
				UE_LOG(LogVaelenWalk, Log, TEXT("%s"), ANSI_TO_TCHAR(Line));
			}
			Vaelen::Scene::TerrainStats All;
			Vaelen::Scene::MeasureChunks(World->Scene(), 0u, All);
			if (Vaelen::Scene::TerrainLine(Size, World->Seed(), 0u, All, Line, Vaelen::Scene::TerrainLineBytes) != 0u)
			{
				UE_LOG(LogVaelenWalk, Log, TEXT("%s"), ANSI_TO_TCHAR(Line));
			}
		}
		const Vaelen::View::LifeView& Life = World->Life();
		const Vaelen::Scene::LayoutStats Laid = Vaelen::Scene::MeasureLayout(World->Layout());
		{
			char Line[Vaelen::Scene::LayoutLineBytes];
			if (Vaelen::Scene::LayoutLine(Size, World->Seed(), Life.Day + 1u, Laid, Line,
										  Vaelen::Scene::LayoutLineBytes) != 0u)
			{
				UE_LOG(LogVaelenWalk, Log, TEXT("%s"), ANSI_TO_TCHAR(Line));
			}
		}
		{
			bool bEquatorIsPlusY = true;
			const uint32 Row = CentroidRow(*World, bEquatorIsPlusY);
			const Vaelen::Scene::SkyStats Sky = Vaelen::Scene::MeasureSky(World->Scene(), World->Climate(), Life, Row);
			char Line[Vaelen::Scene::SkyLineBytes];
			if (Vaelen::Scene::SkyLine(Size, World->Seed(), World->Climate().Day + 1u, Sky, Line,
									   Vaelen::Scene::SkyLineBytes) != 0u)
			{
				UE_LOG(LogVaelenWalk, Log, TEXT("%s"), ANSI_TO_TCHAR(Line));
			}
		}
		// 23.05: the town's line, the Atlas's beside its layout line.
		{
			char Line[Vaelen::Scene::TownLineBytes];
			if (Vaelen::Scene::TownLine(Size, World->Seed(), Life.Day + 1u, Vaelen::Scene::MeasureTown(World->Town()),
										Line, Vaelen::Scene::TownLineBytes) != 0u)
			{
				UE_LOG(LogVaelenWalk, Log, TEXT("%s"), ANSI_TO_TCHAR(Line));
			}
		}
		// 23.02: the wood's line, the Atlas's --scene-flora R by another wiring.
		{
			char Line[Vaelen::Scene::FloraLineBytes];
			if (Vaelen::Scene::FloraLine(Size, World->Seed(), Life.Region, Vaelen::Scene::MeasureFlora(World->Wood()),
										 Line, Vaelen::Scene::FloraLineBytes) != 0u)
			{
				UE_LOG(LogVaelenWalk, Log, TEXT("%s"), ANSI_TO_TCHAR(Line));
			}
		}
		if (Scenery != nullptr)
		{
			const AVaelenScenery::FDrawn D = Scenery->Drawn();
			UE_LOG(LogVaelenWalk, Log,
				   TEXT("LogVaelenWalk: drawn houses %d figures %d (company %d) squares %d road tiles %d pits %d "
						"trees %d blades %d"),
				   D.Houses, D.Figures, D.Company, D.Squares, D.RoadTiles, D.Pits, D.Trees, D.Blades);
		}
	}

	/// 23.03: the look level, set on the sky Vaelen.Walk spawned, and SAID -
	/// the five settings as applied, so the sitting's line is of what the
	/// screen shows and not of what the level meant.
	void Look(const TArray<FString>& Args, UWorld* World_)
	{
		AVaelenSky* Sky = nullptr;
		if (World_ != nullptr)
		{
			for (TActorIterator<AVaelenSky> It(World_); It; ++It)
			{
				Sky = *It;
				break;
			}
		}
		if (Sky == nullptr)
		{
			UE_LOG(LogVaelenWalk, Warning, TEXT("LogVaelenWalk: no sky to look at (Vaelen.Walk first)"));
			return;
		}
		const FVaelenLook L = Args.Num() > 0 ? Sky->SetLook(NumberAt(Args, 0, 1)) : Sky->Look();
		// 23.06: level 0 has no grass either.
		if (AVaelenScenery* Scenery = SceneryOf(World_); Scenery != nullptr && Args.Num() > 0)
		{
			Scenery->SetGrass(L.Level != 0);
		}
		UE_LOG(LogVaelenWalk, Log,
			   TEXT("LogVaelenWalk: LogVaelenLook: level %d: clouds %s, volumetric fog %s, ambient occlusion %.1f, "
					"exposure %.1f-%.1f lux, bloom %.1f"),
			   L.Level, L.bClouds ? TEXT("on") : (L.Level == 2 ? TEXT("no material") : TEXT("off")),
			   L.bVolumetricFog ? TEXT("on") : TEXT("off"), L.AmbientOcclusion, L.ExposureMin, L.ExposureMax, L.Bloom);
	}

	/// 23.07: a screenshot by name, with the sky line beside it in the log, so
	/// the picture and the digest of the world it shows land together.
	void Shot(const TArray<FString>& Args, UWorld* World_)
	{
		UVaelenWorldSubsystem* World = Held(World_);
		if (World == nullptr || !World->Begun() || Args.Num() == 0)
		{
			UE_LOG(LogVaelenWalk, Warning, TEXT("LogVaelenWalk: Vaelen.Shot <name>, on a begun world"));
			return;
		}
		FString Name = Args[0];
		Name += TEXT(".png");
		const FString File = FPaths::Combine(FPaths::ScreenShotDir(), Name);
		FScreenshotRequest::RequestScreenshot(File, false, false);
		bool bEquatorIsPlusY = true;
		const uint32 Row = CentroidRow(*World, bEquatorIsPlusY);
		const Vaelen::Scene::SkyStats Sky =
			Vaelen::Scene::MeasureSky(World->Scene(), World->Climate(), World->Life(), Row);
		char Line[Vaelen::Scene::SkyLineBytes];
		if (Vaelen::Scene::SkyLine(static_cast<uint32>(World->Size()), World->Seed(), World->Climate().Day + 1u, Sky,
								   Line, Vaelen::Scene::SkyLineBytes) != 0u)
		{
			UE_LOG(LogVaelenWalk, Log, TEXT("LogVaelenWalk: shot %s of %s"), *File, ANSI_TO_TCHAR(Line));
		}
	}

	FAutoConsoleCommandWithWorldAndArgs GShot(TEXT("Vaelen.Shot"),
											  TEXT("A screenshot to Saved/Screenshots/<name>.png, its sky line in "
												   "the log. Vaelen.Shot <name>"),
											  FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&Shot));

	// Vaelen.Graphics, not Vaelen.Look: VaelenGame's host command took that
	// name in 15.x and the engine kept the first registered (S5's log:
	// "Console object named 'Vaelen.Look' already exists").
	FAutoConsoleCommandWithWorldAndArgs GLook(TEXT("Vaelen.Graphics"),
											  TEXT("The look level of the sky, 0 (the T400 at ground level) to 2 (the "
												   "full air), and what it set. Vaelen.Graphics [level]"),
											  FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&Look));

	FAutoConsoleCommandWithWorldAndArgs GScene(TEXT("Vaelen.Scene"),
											   TEXT("The three LogVaelenScene lines of the world as it stands, and "
													"what is drawn of the layout"),
											   FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&Scene));

	FAutoConsoleCommandWithWorldAndArgs
		GWalk(TEXT("Vaelen.Walk"),
			  TEXT("Begin AELVOR with the daily cadence, build the ground around the "
				   "played region and stand the walker on it. Vaelen.Walk [size] [years]"),
			  FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&Walk));

	FAutoConsoleCommandWithWorldAndArgs
		GProbe(TEXT("Vaelen.Probe"), TEXT("Line traces against the builder's heights. Vaelen.Probe [n] [biasMm]"),
			   FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&Probe));
} // namespace
