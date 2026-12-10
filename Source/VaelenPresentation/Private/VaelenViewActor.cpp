// VAELEN - VaelenPresentation. Phase 13 tasks 13.07c and 13.08b.
//
// STATUS: UNVERIFIED (engine) since 19.01's ledger - its code has changed after the last build
// that compiled it (b0921, 15.10, 867a129): 18.10's climate wiring - WarmthTypes, the
// WinterSystem, the season told to the harvest (d339068). Parsed against Tools/EngineShim, never
// compiled. Tools/check_engine_status.py holds this line to Tools/engine_builds.txt; the record
// of what earlier builds validated follows.
// BUILD: b0921
//
// UNTIL 19.01: VALIDATED - built by UnrealBuildTool on UE 5.6.1 with MSVC 14.44,
// run in the editor and LOOKED AT on 2026-09-14: AELVOR at 128 and at 256,
// twelve biomes, rivers, towns, roads, and 1467 people standing on 117 tiles of
// one region (6996 on 639 at 256), after the world they came from was
// destroyed. 100 fps on a T400 4GB with 72649 instances.
//
// And measured, not just seen: every figure the engine prints matches
// Tools/Atlas at the same seed and settings, INCLUDING the frame digest
// (ec18241b89c3d246 at 128/120 since 18.10) and the ground digest (8f7f4948f49b6e86) since
// ADR-0135 put the same systems in both. Two halves of one project, one world.
//
// This is the ONE file of the module that knows what a World is, and it knows
// it for exactly as long as it takes to take FOUR views of one - the ground,
// the frame, the network and, since 13.08b, the people. Everything after the
// closing brace of that scope draws from numbers.
#include "VaelenViewActor.h"

#include "Materials/MaterialInterface.h"

#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "HAL/IConsoleManager.h"
#include "UObject/ConstructorHelpers.h"

// The kernel. Nothing above this line knows about it, nothing below knows about
// Unreal, and the two meet only in this file - the same division the atlas
// actor keeps, for the same reason.
#include "Vaelen/Economy/Markets.h"
#include "Vaelen/Economy/Production.h"
#include "Vaelen/Economy/Stocks.h"
#include "Vaelen/Economy/Trade.h"
#include "Vaelen/Economy/Wealth.h"
#include "Vaelen/Economy/Winter.h"
#include "Vaelen/Politics/Polities.h"
#include "Vaelen/Population/Families.h"
#include "Vaelen/Population/Lives.h"
#include "Vaelen/Population/Lod.h"
#include "Vaelen/Population/Needs.h"
#include "Vaelen/Population/Persons.h"
#include "Vaelen/Population/Traits.h"
#include "Vaelen/Population/Warmth.h"
#include "Vaelen/Sim/PreHistory.h"
#include "Vaelen/Sim/World.h"
#include "Vaelen/Sim/WorldGen.h"
#include "Vaelen/Society/Bondage.h"
#include "Vaelen/Society/Norms.h"
#include "Vaelen/Society/Organizations.h"
#include "Vaelen/Society/Standing.h"
#include "Vaelen/View/Take.h"

#include <memory>

DEFINE_LOG_CATEGORY_STATIC(LogVaelenView, Log, All);

namespace
{
	/// Everything the kernel needs to run a world, in the order the headless
	/// gates use it. Copied deliberately from AVaelenAtlasActor's KernelRun
	/// rather than reinvented: the ordering here is the one ADR-0055 settled
	/// after a Phase 06 gate went looking for it, and a second, subtly
	/// different wiring in the same project would be a bug waiting for a year
	/// when the two disagree.
	///
	/// It lives in an anonymous namespace inside the ONE file allowed to know
	/// about worlds. Nothing in VaelenViewDrawer.cpp can name any of it.
	struct FWorldRun
	{
		explicit FWorldRun(uint64 InSeed) : Instance(Config(InSeed)), Ages(Instance, Vaelen::History::PreHistoryRules{})
		{
			using namespace Vaelen::Economy;
			using namespace Vaelen::Politics;
			using namespace Vaelen::Population;
			using namespace Vaelen::Society;

			Persons = PersonTypes::Declare(Instance, Ages);
			Families = FamilyTypes::Declare(Instance);
			Needs = NeedTypes::Declare(Instance);
			Traits = TraitTypes::Declare(Instance);
			Lod = LodTypes::Declare(Instance);
			Organizations = OrganizationTypes::Declare(Instance);
			Standing = StandingTypes::Declare(Instance);
			Norms = NormTypes::Declare(Instance);
			// NINTH, between Norms and Economy, which is exactly where
			// Tools/Atlas declares it. Declaration order fixes component type
			// ids, so a Bondage declared anywhere else would be a different
			// world wearing the same name - ADR-0135.
			Bondage = BondageTypes::Declare(Instance);
			Economy = EconomyTypes::Declare(Instance);
			Production = ProductionTypes::Declare(Instance);
			Markets = MarketTypes::Declare(Instance);
			Trade = TradeTypes::Declare(Instance);
			Wealth = WealthTypes::Declare(Instance);
			Polities = PolityTypes::Declare(Instance);
			// 18.10: the climate, in every wiring at the same position - after
			// Polity, before anything optional (ADR-0153).
			Warmth = WarmthTypes::Declare(Instance);

			LifeRules Life;
			Life.SpouseRequired = 1;
			Lives = std::make_unique<LifeSystem>(Instance, Ages.Types(), Persons, Life);
			Houses = std::make_unique<FamilySystem>(Instance, Ages.Types(), Persons, Families, FamilyRules{});
			Body = std::make_unique<NeedSystem>(Instance, Ages.Types(), Persons, Needs, NeedRules{});
			Minds = std::make_unique<TraitSystem>(Instance, Ages.Types(), Persons, Traits, TraitRules{});
			Bridge = std::make_unique<LodSystem>(Instance, Ages.Types(), Persons, Lod, LodRules{});
			Orgs = std::make_unique<OrganizationSystem>(Instance, Ages.Types(), Persons, Families, Traits,
														Organizations, OrganizationRules{});
			Customs = std::make_unique<NormSystem>(Instance, Ages.Types(), Norms, NormRules{});
			Stocks = std::make_unique<StockSystem>(Instance, Ages.Types(), Persons, Families, Economy, EconomyRules{});
			Harvest = std::make_unique<ProductionSystem>(Instance, Ages.Types(), Persons, Families, Economy, Production,
														 ProductionRules{});
			Fair = std::make_unique<MarketSystem>(Instance, Ages.Types(), Persons, Families, Economy, Markets,
												  ProductionRules{}, MarketRules{});
			Roads_ = std::make_unique<TradeSystem>(Instance, Ages.Types(), Persons, Families, Economy, Markets, Trade,
												   ProductionRules{}, MarketRules{}, TradeRules{});
			Purses = std::make_unique<WealthSystem>(Instance, Ages.Types(), Persons, Families, Economy, Markets, Norms,
													Wealth, WealthRules{});
			Ranks = std::make_unique<StandingSystem>(Instance, Ages.Types(), Persons, Families, Traits, Organizations,
													 Standing, StandingRules{});
			Bonds = std::make_unique<BondageSystem>(Instance, Ages.Types(), Persons, Norms, Standing, Bondage,
													BondageRules{});
			Rulers =
				std::make_unique<PolitySystem>(Instance, Ages.Types(), Persons, Organizations, Polities, PolityRules{});

			Houses->RunAfter("Lod");
			Houses->RunAfter("Norms");
			Houses->ObserveNorms(Norms.Marriage);
			Orgs->RunAfter("Lod");
			Orgs->RunAfter("Traits");
			Orgs->RunAfter("Needs");
			Ranks->RunAfter("Wealth");
			Ranks->ObserveWealth(Wealth.Wealth);
			Stocks->RunAfter("Lod");
			Stocks->ObserveHeirs(Wealth.Heir);
			Harvest->ObserveTraits(Traits.Traits);
			Body->RunAfter("Production");
			Body->ObserveRation(Production.Ration);
			// 18.10: the winter after the stocks and before the harvest; the
			// need system judges the chill; the harvest has a season.
			Winters = std::make_unique<WinterSystem>(Instance, Ages.Types(), Persons, Families, Economy, Warmth,
													 WinterRules{});
			Winters->RunAfter("Stocks");
			Winters->ObserveSettlements(Trade.Settlement);
			Harvest->RunAfter("Winter");
			Harvest->ObserveClimate(Vaelen::WorldGen::ClimateRules{});
			Body->ObserveWinter(Warmth, WarmthRules{});
			Rulers->RunAfter("Lod");

			Instance.Systems().Add(Lives.get());
			Instance.Systems().Add(Houses.get());
			Instance.Systems().Add(Body.get());
			Instance.Systems().Add(Minds.get());
			Instance.Systems().Add(Bridge.get());
			Instance.Systems().Add(Orgs.get());
			Instance.Systems().Add(Customs.get());
			Instance.Systems().Add(Stocks.get());
			Instance.Systems().Add(Winters.get());
			Instance.Systems().Add(Harvest.get());
			Instance.Systems().Add(Fair.get());
			Instance.Systems().Add(Roads_.get());
			Instance.Systems().Add(Purses.get());
			Instance.Systems().Add(Ranks.get());
			Instance.Systems().Add(Bonds.get());
			Instance.Systems().Add(Rulers.get());
			Instance.Build();
		}

		static Vaelen::WorldConfig Config(uint64 InSeed)
		{
			Vaelen::WorldConfig C;
			C.Seed = InSeed;
			return C;
		}

		/// The region with the most people: the one worth simulating person by
		/// person. Ties go to the lower index so the choice is the same on
		/// every machine, which is the whole point of asking.
		Vaelen::uint32 Busiest() const
		{
			Vaelen::uint32 Best = 0;
			Vaelen::uint32 People = 0;
			Instance.Components()
				.GetPool(Ages.Types().World.RegionTypes_.Region)
				.ForEach(
					[&](Vaelen::EntityHandle H, const Vaelen::WorldGen::RegionInfo& R)
					{
						const Vaelen::History::RegionPopulation* P =
							Instance.Components().GetPool(Ages.Types().Population.Population).TryGet(H);
						if (P != nullptr && (P->Total > People || (P->Total == People && R.Index < Best)))
						{
							People = P->Total;
							Best = R.Index;
						}
					});
			return Best;
		}

		/// What the view is to be told to look at. People and roads; the rest
		/// of the optional sources are left off because this world does not
		/// declare them, and 13.01 was built so that a view of a world without
		/// an economy says 0 roads rather than refusing to be taken.
		Vaelen::View::ViewSources Sources() const
		{
			Vaelen::View::ViewSources S;
			S.Types = Ages.Types();
			S.Persons = Persons;
			// BOTH halves, and the second was the easier one to miss: a world
			// can run BondageSystem all century and the view still reports
			// nobody bound, because RegionView::Bound is only filled when the
			// source names the types. ADR-0135 found the system missing; the
			// source was missing too, in the same file, ten lines away.
			S.HasBondage = true;
			S.Bondage = Bondage;
			S.HasTrade = true;
			S.Trade = Trade;
			// 18.10: the page says the weather, as the headless run's does.
			S.HasClimate = true;
			S.HasWarmth = true;
			S.Warmth = Warmth;
			return S;
		}

		Vaelen::World Instance;
		Vaelen::History::PreHistory Ages;
		Vaelen::Population::PersonTypes Persons;
		Vaelen::Population::FamilyTypes Families;
		Vaelen::Population::NeedTypes Needs;
		Vaelen::Population::TraitTypes Traits;
		Vaelen::Population::LodTypes Lod;
		Vaelen::Society::OrganizationTypes Organizations;
		Vaelen::Society::StandingTypes Standing;
		Vaelen::Society::NormTypes Norms;
		Vaelen::Society::BondageTypes Bondage;
		Vaelen::Economy::EconomyTypes Economy;
		Vaelen::Economy::ProductionTypes Production;
		Vaelen::Economy::MarketTypes Markets;
		Vaelen::Economy::TradeTypes Trade;
		Vaelen::Economy::WealthTypes Wealth;
		Vaelen::Politics::PolityTypes Polities;
		Vaelen::Population::WarmthTypes Warmth; ///< 18.10
		std::unique_ptr<Vaelen::Population::LifeSystem> Lives;
		std::unique_ptr<Vaelen::Population::FamilySystem> Houses;
		std::unique_ptr<Vaelen::Population::NeedSystem> Body;
		std::unique_ptr<Vaelen::Population::TraitSystem> Minds;
		std::unique_ptr<Vaelen::Population::LodSystem> Bridge;
		std::unique_ptr<Vaelen::Society::OrganizationSystem> Orgs;
		std::unique_ptr<Vaelen::Society::NormSystem> Customs;
		std::unique_ptr<Vaelen::Economy::StockSystem> Stocks;
		std::unique_ptr<Vaelen::Economy::WinterSystem> Winters; ///< 18.10
		std::unique_ptr<Vaelen::Economy::ProductionSystem> Harvest;
		std::unique_ptr<Vaelen::Economy::MarketSystem> Fair;
		std::unique_ptr<Vaelen::Economy::TradeSystem> Roads_;
		std::unique_ptr<Vaelen::Economy::WealthSystem> Purses;
		std::unique_ptr<Vaelen::Society::StandingSystem> Ranks;
		std::unique_ptr<Vaelen::Society::BondageSystem> Bonds;
		std::unique_ptr<Vaelen::Politics::PolitySystem> Rulers;
	};

	UHierarchicalInstancedStaticMeshComponent* MakeLayer(AActor* Owner, USceneComponent* Under, const TCHAR* Name)
	{
		UHierarchicalInstancedStaticMeshComponent* C =
			Owner->CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(Name);
		// Mobility BEFORE attachment: the engine checks the pair when the attach
		// resolves, and the order this is written in is the order it reads.
		C->SetMobility(EComponentMobility::Static);
		C->SetupAttachment(Under);
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetCastShadow(false);
		return C;
	}
} // namespace

AVaelenViewActor::AVaelenViewActor()
{
	PrimaryActorTick.bCanEverTick = false;
	Plate = CreateDefaultSubobject<USceneComponent>(TEXT("Plate"));
	// STATIC, and the four layers below would not attach to it otherwise.
	//
	// A USceneComponent is Movable by default, and Unreal refuses to attach a
	// Static child to a Movable parent - correctly, since a static child cannot
	// follow a parent that moves. 13.09's log said so four times and the world
	// still drew, which is what made it worth writing down:
	//
	//     AttachTo : 'Plate' is not static, cannot attach 'Ground' which is
	//     static. Aborting.
	//
	// Unattached, the layers are placed in world space and AELVOR appears at
	// the world origin no matter where the actor is. It looked right for as
	// long as the actor happened to be at the origin too, and the first person
	// to DRAG this actor would have watched the world stay behind.
	//
	// Static rather than making the layers Movable: nothing here ever moves,
	// and static instanced meshes are what lets 65536 slabs draw at 100 fps on
	// an entry-level card.
	Plate->SetMobility(EComponentMobility::Static);
	RootComponent = Plate;
	Ground = MakeLayer(this, Plate, TEXT("Ground"));
	Towns = MakeLayer(this, Plate, TEXT("Towns"));
	Roads = MakeLayer(this, Plate, TEXT("Roads"));
	Folk = MakeLayer(this, Plate, TEXT("Folk"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded())
	{
		Ground->SetStaticMesh(Cube.Object);
		Towns->SetStaticMesh(Cube.Object);
		Roads->SetStaticMesh(Cube.Object);
		Folk->SetStaticMesh(Cube.Object);
	}

	// If the project has a tile material by the name this module expects, take
	// it as the default. Still overridable in the Details panel, and still
	// perfectly happy without it - the world draws colourless rather than not
	// at all, which is why TileMaterial is not required.
	//
	// This default exists because the alternative failed in practice, three
	// times in one sitting: the command spawns the actor into an unsaved level,
	// so closing the editor takes the actor and the assignment with it, and the
	// next run comes back grey with no hint why. A setting a user must redo
	// after every restart is a setting that will be wrong most of the time.
	// S5 (2026-12-10): /Game/M_VaelenTile was never made and its lookup put an
	// error dialog on every launch; the ground's vertex-colour material of
	// 23.01 stands in, the same paint the walk uses.
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Paint(
		TEXT("/Game/Vaelen/Materials/M_Ground.M_Ground"));
	if (Paint.Succeeded())
	{
		TileMaterial = Paint.Object;
	}
}

void AVaelenViewActor::BeginPlay()
{
	Super::BeginPlay();
}

void AVaelenViewActor::Clear()
{
	if (Ground != nullptr)
	{
		Ground->ClearInstances();
	}
	if (Towns != nullptr)
	{
		Towns->ClearInstances();
	}
	if (Roads != nullptr)
	{
		Roads->ClearInstances();
	}
	if (Folk != nullptr)
	{
		Folk->ClearInstances();
	}
	Report = TEXT("cleared");
}

void AVaelenViewActor::BuildFromView()
{
	Clear();

	// The four views, declared OUTSIDE the scope that owns the world. That
	// placement is the whole task: they are filled inside it and read after it
	// has closed.
	Vaelen::View::MapView Map;
	Vaelen::View::WorldView Frame;
	Vaelen::View::NetView Net;
	Vaelen::View::PeopleView People;

	const double Started = FPlatformTime::Seconds();
	double Simulated = 0.0;
	{
		FWorldRun Run(static_cast<uint64>(Seed));

		Vaelen::WorldGenConfig Gen;
		Gen.Width = static_cast<Vaelen::uint32>(FMath::Clamp(WorldSize, 32, 512));
		Gen.Height = Gen.Width;
		if (!Run.Ages.Generate(Gen, static_cast<Vaelen::uint32>(FMath::Max(0, PreHistoryYears))))
		{
			Report = TEXT("generation failed");
			UE_LOG(LogVaelenView, Error, TEXT("AELVOR: generation failed"));
			return;
		}
		// One region simulated person by person, chosen after the pre-history
		// rather than before it: ADR-0122 found that asking at year zero gives
		// a DIFFERENT world, because nobody has spread yet and the busiest
		// region is not yet busy.
		Vaelen::Population::RequestDetail(Run.Instance, Run.Lod, Run.Busiest());
		Run.Ages.Run(static_cast<Vaelen::uint32>(FMath::Max(0, Years)));
		Simulated = FPlatformTime::Seconds() - Started;

		const Vaelen::View::ViewSources From = Run.Sources();
		Vaelen::View::TakeMapView(Run.Instance, From, Map);
		Vaelen::View::TakeView(Run.Instance, From, Frame);
		Vaelen::View::TakeNetView(Run.Instance, From, Net);
		Vaelen::View::TakePeopleView(Run.Instance, From, People);
	}
	// THE WORLD IS GONE. Its entities, its components, its map and its event
	// log were destroyed by the brace above. Everything below draws from three
	// blocks of numbers that outlived it, and if any of them were secretly
	// holding a handle back into it, what follows would be garbage or a crash.
	// That is not a side effect of the design; it IS the design, and this is
	// the only place in the project where a person can watch it happen.

	FVaelenDrawSettings How;
	How.TileSize = TileSize;
	How.ReliefFraction = ReliefFraction;
	How.SlabHeight = SlabHeight;

	FVaelenDrawTally Tally;
	// Before anything is drawn, so that changing the material in the Details
	// panel and running again is enough to see it.
	if (TileMaterial != nullptr)
	{
		Ground->SetMaterial(0, TileMaterial);
		Towns->SetMaterial(0, TileMaterial);
		Roads->SetMaterial(0, TileMaterial);
		Folk->SetMaterial(0, TileMaterial);
	}
	int32 Painted = 0;
	Tally.Tiles = VaelenViewDrawer::DrawGround(Map, How, Ground, Tally.Land, Painted);
	UE_LOG(LogVaelenView, Display, TEXT("AELVOR ground: %d distinct colours written to %d instances"), Painted,
		   Tally.Tiles);
	Tally.Towns = VaelenViewDrawer::DrawTowns(Frame, Map, How, Towns);
	Tally.Roads = VaelenViewDrawer::DrawRoads(Net, Frame, Map, How, Roads, Tally.SkippedRoads);
	if (bDrawPeople)
	{
		Tally.Folk = VaelenViewDrawer::DrawFolk(People, Map, How, Folk, Tally.SkippedFolk, Tally.FolkTiles);
	}

	// What the people weigh and who they are, printed for the reason the biome
	// histogram is printed: a crowd of nine hundred stacked on one tile and a
	// crowd spread over a province are the same picture from above, and only a
	// count of distinct tiles tells them apart. The digest is here so this line
	// can be set beside the headless suite's, which reports the same number.
	const Vaelen::View::PeopleStats Counted = Vaelen::View::MeasurePeopleView(People);
	UE_LOG(LogVaelenView, Display,
		   TEXT("AELVOR people: %u in the view, %u living in %u regions, oldest %u, %u bytes, digest %016llx - drawn ")
			   TEXT("%d on %d tiles, %d unplaced"),
		   Counted.People, Counted.Living, Counted.Regions, Counted.Oldest, Counted.Bytes,
		   static_cast<unsigned long long>(Counted.Digest), Tally.Folk, Tally.FolkTiles, Tally.SkippedFolk);

	const Vaelen::View::ViewStats Weighed = Vaelen::View::MeasureView(Frame);
	// THE DIGEST, PRINTED, which is the point of ADR-0135 and not a side effect
	// of it. Restoring a check nobody can read restores nothing: with bondage
	// wired in, this number is now the same number Tools/Atlas publishes for
	// the same seed and settings, and a person can hold the two side by side.
	//
	//     Tools/Atlas --size 128 --years 120   frame 0xec18241b89c3d246 (18.10)
	//
	// If they ever differ again, the engine and the headless kernel have
	// stopped simulating the same world, and this line is where that shows.
	const Vaelen::View::MapStats GroundDigest = Vaelen::View::MeasureMapView(Map);
	UE_LOG(LogVaelenView, Display, TEXT("AELVOR digests: frame %016llx, ground %016llx - compare with Tools/Atlas"),
		   static_cast<unsigned long long>(Weighed.Digest), static_cast<unsigned long long>(GroundDigest.Digest));
	// How many tiles of each biome the DRAWER was handed. Printed because a
	// wrong palette is invisible from a screenshot: a map drawn in one flat
	// colour looks the same whether the world has no weather or the table
	// reading it is broken, and only a number tells the two apart.
	const Vaelen::View::MapStats& Grounded = GroundDigest;
	FString Weather;
	for (Vaelen::uint32 b = 0; b < Vaelen::View::BiomeKinds; ++b)
	{
		if (Grounded.Biomes[b] != 0)
		{
			Weather += FString::Printf(TEXT(" %u:%u"), b, Grounded.Biomes[b]);
		}
	}
	UE_LOG(LogVaelenView, Display, TEXT("AELVOR biomes (index:tiles):%s"), *Weather);
	Report = FString::Printf(
		TEXT(
			"AELVOR %dx%d, year %u: %d tiles (%d land), %u regions (%u peopled), %u living, %d towns, %d roads of %d, ")
			TEXT("view %u bytes, simulated in %.2f s"),
		WorldSize, WorldSize, Frame.Year, Tally.Tiles, Tally.Land, Weighed.Regions, Weighed.Peopled, Frame.People,
		Tally.Towns, Tally.Roads, static_cast<int32>(Net.Routes.size()), Weighed.Bytes, Simulated);
	Report += FString::Printf(TEXT(", %d people drawn on %d tiles"), Tally.Folk, Tally.FolkTiles);
	if (Tally.SkippedFolk > 0)
	{
		// Living people in a region the ground gives no land to. Said out loud
		// for DrawRoads' reason: two views that are meant to agree do not.
		Report += FString::Printf(TEXT(" - %d people not drawn, their region owns no land"), Tally.SkippedFolk);
	}
	if (Tally.SkippedRoads > 0)
	{
		// Said out loud rather than swallowed: a road the frame could not place
		// is a gap between two views that are meant to agree.
		Report += FString::Printf(TEXT(" - %d roads not drawn, regions missing from the frame"), Tally.SkippedRoads);
	}
	UE_LOG(LogVaelenView, Display, TEXT("%s"), *Report);
}

namespace
{
	/// A console command, so that the view can be drawn without an editor
	/// viewport: `Vaelen.View [size] [years]`.
	///
	/// It exists because the GUI is not always available and should not be the
	/// only way in. The first machine to try 13.07c could run
	/// `UnrealEditor-Cmd -ExecCmds="Vaelen.Atlas 128" -nullrhi` perfectly well
	/// and could not open the editor at all - a fresh install with an empty
	/// derived-data cache, several thousand shaders to compile. The atlas actor
	/// had a console command and was reachable; this one did not and was not.
	///
	/// Under -nullrhi nothing is DRAWN, and the instances go nowhere. What still
	/// happens is everything that matters for checking the work: the world is
	/// built, the four views are taken, the world is destroyed, and the tally
	/// and the report are computed from what outlived it. The numbers can be
	/// compared to the headless tool without a single pixel.
	void DrawFromView(const TArray<FString>& Args, UWorld* World_)
	{
		if (World_ == nullptr)
		{
			UE_LOG(LogVaelenView, Error, TEXT("Vaelen.View: no world"));
			return;
		}
		AVaelenViewActor* View = nullptr;
		for (TActorIterator<AVaelenViewActor> It(World_); It; ++It)
		{
			View = *It;
			break;
		}
		if (View == nullptr)
		{
			View = World_->SpawnActor<AVaelenViewActor>();
		}
		if (View == nullptr)
		{
			UE_LOG(LogVaelenView, Error, TEXT("Vaelen.View: could not spawn the actor"));
			return;
		}
		if (Args.Num() > 0)
		{
			View->WorldSize = FCString::Atoi(*Args[0]);
		}
		if (Args.Num() > 1)
		{
			View->Years = FCString::Atoi(*Args[1]);
		}
		View->BuildFromView();
	}

	FAutoConsoleCommandWithWorldAndArgs GDrawFromView(
		TEXT("Vaelen.View"),
		TEXT("Draw AELVOR from the view of 13.01 alone, the world dropped first. Vaelen.View [size] [years]"),
		FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&DrawFromView));
} // namespace
