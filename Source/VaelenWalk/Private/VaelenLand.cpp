// VAELEN - VaelenWalk
// Phase 19 task 19.06: the ground one walks on, uploaded. See VaelenLand.h.
//
// STATUS: UNVERIFIED (engine) since 23.01 (2026-10-02): the ground takes
// M_Ground when the commandlet has written it - parsed against
// Tools/EngineShim, not yet built; sitting S5 builds it. Build b1001
// (d96a418) compiled the 19.06-19.11b land as it stood.
#include "VaelenLand.h"

#include "CollisionQueryParams.h"
#include "Engine/Engine.h"
#include "Engine/EngineTypes.h"
#include "Engine/HitResult.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "Materials/Material.h"
#include "ProceduralMeshComponent.h"
#include "Engine/GameInstance.h"
#include "EngineUtils.h"
#include "UObject/ConstructorHelpers.h"
#include "Vaelen/Core/Hash.h"
#include "Vaelen/Scene/Fence.h"
#include "Vaelen/Scene/Sky.h"
#include "VaelenSky.h"

#include <vector>
#include "VaelenWorldSubsystem.h"

AVaelenLand::AVaelenLand()
{
	// No Tick: the ground moves when the views are retaken, and then only its
	// colours (ADR-0138: nothing of the world moves on a frame).
	PrimaryActorTick.bCanEverTick = false;
	Mesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Ground"));
	// Complex as simple: the walker's capsule meets the triangles themselves,
	// which is what Vaelen.Probe measures against the builder.
	Mesh->bUseComplexAsSimpleCollision = true;
	Mesh->bUseAsyncCooking = false;
	RootComponent = Mesh;
	// The walls (19.11b): a component of their own, attached under the ground,
	// answering the pawn and nothing the camera or a trace asks.
	Walls = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("FenceWalls"));
	Walls->SetupAttachment(Mesh);
	Walls->bUseComplexAsSimpleCollision = true;
	Walls->bUseAsyncCooking = false;
	Walls->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	Walls->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
	// 23.01: the ground's own material, written by the commandlet - the
	// vertex colour under a rock mask on the slopes and a grain of noise; the
	// engine's vertex-colour material when it has not been written. The 13.x
	// tile material (/Game/M_VaelenTile) was never made: asking for it put an
	// error and a dialog on every launch (S5), so it is no longer asked for.
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Ground(
		TEXT("/Game/Vaelen/Materials/M_Ground.M_Ground"));
	Paint = Ground.Succeeded() ? Ground.Object : nullptr;
}

namespace
{
	/// The kernel's triangles, each turned the other way round for Unreal.
	/// Terrain.h winds them counter-clockwise seen from above in its
	/// right-handed frame, and called that a BELIEF until a sitting looked
	/// (19.05). S5 looked (2026-12-10): the ground was never drawn from above,
	/// on the first day or after - viewmode unlit showed the sky under the
	/// horizon round the walker, the far hills seen from beneath, the walker
	/// standing on the collision all along. Unreal culled every triangle the
	/// kernel faced up. The kernel's lists, and every digest of them, stay
	/// as they are; only the upload swaps each triangle's last two corners.
	void AddTriangles(const std::vector<Vaelen::uint32>& From, TArray<int32>& Into)
	{
		Into.Reserve(Into.Num() + static_cast<int32>(From.size()));
		for (size_t T = 0; T + 2u < From.size(); T += 3u)
		{
			Into.Add(static_cast<int32>(From[T]));
			Into.Add(static_cast<int32>(From[T + 2u]));
			Into.Add(static_cast<int32>(From[T + 1u]));
		}
	}

	/// The vertex colours, softened across tile edges for the eye only. The
	/// kernel gives every lattice point its tile's colour (Terrain.cpp), so a
	/// tile's edge is a hard step - S5 (2026-12-10) saw squares of orange and
	/// green 250 m across. A box average over half a tile each way, in two
	/// passes along the chunk's rows and columns, clamped at the chunk's edge
	/// (a faint seam where two chunks meet is the price). The kernel's colours
	/// and every digest of them stay as they are.
	void SoftColours(const Vaelen::Scene::TerrainMesh& M, Vaelen::int32 Steps, TArray<FLinearColor>& Into)
	{
		const int32 Count = static_cast<int32>(M.Vertices.size());
		const int32 Across = static_cast<int32>(M.Across);
		Into.SetNum(Count);
		if (Count == 0 || Across <= 0 || Count % Across != 0)
		{
			return;
		}
		const int32 Down = Count / Across;
		const int32 Stride = M.Stride == 0u ? 1 : static_cast<int32>(M.Stride);
		const int32 Half = Steps / (2 * Stride);
		const int32 Reach = Half < 1 ? 1 : Half;
		// Sums of the 0-255 channels along each row, then down each column.
		std::vector<int32> Rows(static_cast<size_t>(Count) * 3u, 0);
		for (int32 J = 0; J < Down; ++J)
		{
			for (int32 I = 0; I < Across; ++I)
			{
				const int32 From = I - Reach < 0 ? 0 : I - Reach;
				const int32 To = I + Reach > Across - 1 ? Across - 1 : I + Reach;
				int32 R = 0, G = 0, B = 0;
				for (int32 K = From; K <= To; ++K)
				{
					const Vaelen::Scene::TerrainVertex& V = M.Vertices[static_cast<size_t>(J * Across + K)];
					R += V.R;
					G += V.G;
					B += V.B;
				}
				const int32 N = To - From + 1;
				const size_t At = static_cast<size_t>(J * Across + I) * 3u;
				Rows[At] = R / N;
				Rows[At + 1u] = G / N;
				Rows[At + 2u] = B / N;
			}
		}
		for (int32 J = 0; J < Down; ++J)
		{
			const int32 From = J - Reach < 0 ? 0 : J - Reach;
			const int32 To = J + Reach > Down - 1 ? Down - 1 : J + Reach;
			const int32 N = To - From + 1;
			for (int32 I = 0; I < Across; ++I)
			{
				int32 R = 0, G = 0, B = 0;
				for (int32 K = From; K <= To; ++K)
				{
					const size_t At = static_cast<size_t>(K * Across + I) * 3u;
					R += Rows[At];
					G += Rows[At + 1u];
					B += Rows[At + 2u];
				}
				Into[J * Across + I] =
					FLinearColor(static_cast<float>(R / N) / 255.0f, static_cast<float>(G / N) / 255.0f,
								 static_cast<float>(B / N) / 255.0f, 1.0f);
			}
		}
	}
} // namespace

bool AVaelenLand::Build(const Vaelen::Scene::Ground& G, const Vaelen::View::ClimateView& Climate, uint32 Region)
{
	// Region 0 is nobody's (the review of 2026-09-27): to the scene it means
	// the whole map, to this loop it meant every chunk holding sea, 59 of 64
	// - cooked, walled by nothing, and printed under a line saying "all".
	// Nothing is built for it; Vaelen.Walk says so when nobody was taken up.
	if (G.Width == 0u || G.Height == 0u || Region == 0u)
	{
		return false;
	}
	Region_ = Region;
	Across_ = Vaelen::Scene::ChunksAcross(G);
	Down_ = Vaelen::Scene::ChunksDown(G);
	NearChunks.Empty();
	NearMeshes.Empty();
	NearMeshes.SetNum(static_cast<int32>(Across_ * Down_));
	NearStats = Vaelen::Scene::TerrainStats{};
	Mesh->ClearAllMeshSections();
	for (uint32 CY = 0; CY < Down_; ++CY)
	{
		for (uint32 CX = 0; CX < Across_; ++CX)
		{
			// Near: a chunk holding a tile of the played region - exactly the
			// chunks `VaelenAtlas --scene-terrain R` measures, BY THE SAME RULE
			// (Scene::ChunkHolds), so the two lines can be compared byte for byte.
			NearChunks.Add(Vaelen::Scene::ChunkHolds(G, CX, CY, Region) ? 1u : 0u);
		}
	}
	// The far chunks first and the near ones last (19.11b): every section
	// created with collision re-cooks the collision of every section that has
	// it, so the near chunks - the only ones with collision - go in when
	// nothing else with collision is there to re-cook but themselves.
	for (int32 Pass = 0; Pass < 2; ++Pass)
	{
		for (uint32 CY = 0; CY < Down_; ++CY)
		{
			for (uint32 CX = 0; CX < Across_; ++CX)
			{
				const bool Near = NearChunks[static_cast<int32>(CY * Across_ + CX)] != 0u;
				if (Near == (Pass == 1))
				{
					Upload(G, Climate, CX, CY, Near);
				}
			}
		}
	}
	return true;
}

UMaterialInterface* AVaelenLand::PaintFor() const
{
	if (Paint != nullptr)
	{
		return Paint;
	}
	return GEngine != nullptr ? static_cast<UMaterialInterface*>(GEngine->VertexColorMaterial) : nullptr;
}

void AVaelenLand::Upload(const Vaelen::Scene::Ground& G, const Vaelen::View::ClimateView& Climate, uint32 CX, uint32 CY,
						 bool Near)
{
	Vaelen::Scene::TerrainMesh Cut;
	const uint32 Stride = Near ? 1u : static_cast<uint32>(G.Scale.Steps);
	if (!Vaelen::Scene::BuildChunk(G, CX, CY, Stride, Cut))
	{
		return;
	}
	const int32 Section = static_cast<int32>(CY * Across_ + CX);
	if (Near)
	{
		// Measured BEFORE the snow, and once: the terrain line is the ground's,
		// the same one whatever the day (Atlas.SceneTerrain128's rule). The
		// bare mesh is kept for Repaint; the snow goes on the copy uploaded.
		Vaelen::Scene::MeasureTerrain(Cut, NearStats);
		if (NearMeshes.IsValidIndex(Section))
		{
			NearMeshes[Section] = Cut;
		}
		Vaelen::Scene::ApplyClimate(G, Climate, Cut);
	}
	TArray<FVector> Vertices;
	TArray<int32> Triangles;
	TArray<FVector> Normals;
	TArray<FVector2D> UV0;
	TArray<FLinearColor> Colours;
	TArray<FProcMeshTangent> Tangents;
	const double Tile = static_cast<double>(G.Scale.CmPerTile);
	for (const Vaelen::Scene::TerrainVertex& V : Cut.Vertices)
	{
		Vertices.Add(FVector(static_cast<double>(V.X), static_cast<double>(V.Y), static_cast<double>(V.Z)));
		Normals.Add(FVector(static_cast<double>(V.NX) / 32767.0, static_cast<double>(V.NY) / 32767.0,
							static_cast<double>(V.NZ) / 32767.0));
		UV0.Add(FVector2D(static_cast<double>(V.X) / Tile, static_cast<double>(V.Y) / Tile));
		Tangents.Add(FProcMeshTangent(1.0f, 0.0f, 0.0f));
	}
	AddTriangles(Cut.Triangles, Triangles);
	SoftColours(Cut, G.Scale.Steps, Colours);
	Mesh->CreateMeshSection_LinearColor(Section, Vertices, Triangles, Normals, UV0, Colours, Tangents, Near);
	// A material PER SECTION (19.11b): a procedural mesh takes one for each,
	// and a section without one is drawn with the engine's default, which
	// ignores the vertex colours everything here is painted with.
	Mesh->SetMaterial(Section, PaintFor());
}

void AVaelenLand::Repaint(const Vaelen::Scene::Ground& G, const Vaelen::View::ClimateView& Climate)
{
	if (Region_ == 0u || NearChunks.Num() == 0)
	{
		return;
	}
	// The near chunks' colours again, snow and all, painted on a copy of the
	// bare mesh kept at Build - the chunk is not built again (the review of
	// 2026-09-27). Each near section is CREATED again, as Upload creates it,
	// collision and all. S5 (2026-12-10) saw both in-place updates fail on
	// UE 5.6: with empty position arrays the update applied nothing ("different
	// number of vertices [Previous: 16641, New: 0]", the snow never repainted),
	// and with every array full (0b1567e) the near ground stopped drawing at
	// the first turned day - viewmode unlit showed the sky under the horizon
	// where the walker stood, the walker still standing on its collision. The
	// price is the one 19.11b paid to avoid: every section re-created re-cooks
	// the near collision, so a turned day costs one cook per near chunk.
	const double Tile = static_cast<double>(G.Scale.CmPerTile);
	for (int32 Section = 0; Section < NearChunks.Num() && Section < NearMeshes.Num(); ++Section)
	{
		if (NearChunks[Section] == 0u || NearMeshes[Section].Vertices.empty())
		{
			continue;
		}
		Vaelen::Scene::TerrainMesh Snowed = NearMeshes[Section];
		Vaelen::Scene::ApplyClimate(G, Climate, Snowed);
		TArray<FVector> Vertices;
		TArray<int32> Triangles;
		TArray<FVector> Normals;
		TArray<FVector2D> UV0;
		TArray<FLinearColor> Colours;
		TArray<FProcMeshTangent> Tangents;
		for (const Vaelen::Scene::TerrainVertex& V : Snowed.Vertices)
		{
			Vertices.Add(FVector(static_cast<double>(V.X), static_cast<double>(V.Y), static_cast<double>(V.Z)));
			Normals.Add(FVector(static_cast<double>(V.NX) / 32767.0, static_cast<double>(V.NY) / 32767.0,
								static_cast<double>(V.NZ) / 32767.0));
			UV0.Add(FVector2D(static_cast<double>(V.X) / Tile, static_cast<double>(V.Y) / Tile));
			Tangents.Add(FProcMeshTangent(1.0f, 0.0f, 0.0f));
		}
		AddTriangles(Snowed.Triangles, Triangles);
		SoftColours(Snowed, G.Scale.Steps, Colours);
		Mesh->CreateMeshSection_LinearColor(Section, Vertices, Triangles, Normals, UV0, Colours, Tangents, true);
		Mesh->SetMaterial(Section, PaintFor());
	}
}

uint32 AVaelenLand::TerrainLine(uint32 Size, uint64 Seed, char* Out, uint32 Bytes) const
{
	if (Region_ == 0u)
	{
		return 0u;
	}
	return Vaelen::Scene::TerrainLine(Size, Seed, Region_, NearStats, Out, Bytes);
}

int32 AVaelenLand::Probe(const Vaelen::Scene::Ground& G, int32 N, double BiasCm, double& OutMaxCm,
						 int32& OutMisses) const
{
	OutMaxCm = 0.0;
	OutMisses = 0;
	if (Region_ == 0u || N <= 0 || GetWorld() == nullptr)
	{
		return 0;
	}
	// The near chunks' tiles, as a list to pick from by hash: the same N
	// points for the same world, so two sittings probe the same ground.
	TArray<uint32> Tiles;
	for (uint32 T = 0; T < G.Width * G.Height; ++T)
	{
		if (G.Region[T] == Region_)
		{
			Tiles.Add(T);
		}
	}
	if (Tiles.Num() == 0)
	{
		return 0;
	}
	const int64 C = G.Scale.CmPerTile;
	int32 Made = 0;
	for (int32 i = 0; i < N; ++i)
	{
		const Vaelen::Hash64 H =
			Vaelen::HashCombine(Vaelen::HashUInt64(0x19060001ull), Vaelen::HashUInt64(static_cast<uint64>(i)));
		const uint32 T = Tiles[static_cast<int32>(H % static_cast<Vaelen::Hash64>(Tiles.Num()))];
		int64 X = 0, Y = 0;
		Vaelen::Scene::PointOfTile(G, T, X, Y);
		// Somewhere in the tile, off its centre: the relief between centres is
		// the invented part, and the part worth probing.
		X += static_cast<int64>((H >> 20) % static_cast<Vaelen::Hash64>(C)) - C / 2;
		Y += static_cast<int64>((H >> 40) % static_cast<Vaelen::Hash64>(C)) - C / 2;
		const double Built = static_cast<double>(Vaelen::Scene::HeightAt(G, X, Y));
		FHitResult Hit;
		const FVector From(static_cast<double>(X), static_cast<double>(Y), Built + 100000.0);
		const FVector To(static_cast<double>(X), static_cast<double>(Y), Built - 100000.0);
		++Made;
		if (!GetWorld()->LineTraceSingleByChannel(Hit, From, To, ECC_Visibility) || !Hit.bBlockingHit)
		{
			++OutMisses;
			continue;
		}
		const double Traced = static_cast<double>(Hit.ImpactPoint.Z) + BiasCm;
		const double Gap = Traced > Built ? Traced - Built : Built - Traced;
		OutMaxCm = Gap > OutMaxCm ? Gap : OutMaxCm;
	}
	return Made;
}

int32 AVaelenLand::BuildFenceWalls(const Vaelen::Scene::Ground& G, uint32 Region)
{
	if (Region_ == 0u || G.Width == 0u)
	{
		return 0;
	}
	Walls->ClearAllMeshSections();
	FencedRegion = Region;
	std::vector<Vaelen::Scene::FenceEdge> Fence;
	Vaelen::Scene::BuildFence(G, Region, Fence);
	TArray<FVector> Vertices;
	TArray<int32> Triangles;
	TArray<FVector> Normals;
	TArray<FVector2D> UV0;
	TArray<FLinearColor> Colours;
	TArray<FProcMeshTangent> Tangents;
	// Every wall from 2 m under the lowest point of the near ground to 4 m
	// over its highest (19.11b): an edge is a whole tile side, and the ground
	// between its two corners rises above or falls below the corners' own
	// heights on a slope - a wall sized from the corners alone had holes.
	const double Low = static_cast<double>(NearStats.MinZ) - 200.0;
	const double High = static_cast<double>(NearStats.MaxZ) + 400.0;
	for (const Vaelen::Scene::FenceEdge& E : Fence)
	{
		const int32 First = Vertices.Num();
		Vertices.Add(FVector(E.X0, E.Y0, Low));
		Vertices.Add(FVector(E.X1, E.Y1, Low));
		Vertices.Add(FVector(E.X1, E.Y1, High));
		Vertices.Add(FVector(E.X0, E.Y0, High));
		for (int32 i = 0; i < 4; ++i)
		{
			Normals.Add(FVector(0.0, 0.0, 1.0));
			UV0.Add(FVector2D(0.0, 0.0));
			Colours.Add(FLinearColor(0.0f, 0.0f, 0.0f, 0.0f));
			Tangents.Add(FProcMeshTangent(1.0f, 0.0f, 0.0f));
		}
		// Both windings: a wall met from either side, whatever culling does.
		for (const int32 Index : {First, First + 1, First + 2, First, First + 2, First + 3, First + 2, First + 1, First,
								  First + 3, First + 2, First})
		{
			Triangles.Add(Index);
		}
	}
	if (Vertices.Num() == 0)
	{
		return 0;
	}
	Walls->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UV0, Colours, Tangents, true);
	Walls->SetMeshSectionVisible(0, false);
	return static_cast<int32>(Fence.size());
}

void AVaelenLand::OnViewsTaken()
{
	UWorld* Level = GetWorld();
	if (Level == nullptr || Level->GetGameInstance() == nullptr)
	{
		return;
	}
	const UVaelenWorldSubsystem* World = Level->GetGameInstance()->GetSubsystem<UVaelenWorldSubsystem>();
	if (World == nullptr || !World->Begun())
	{
		return;
	}
	// The ground follows the life (19.11b): after a crossing or another life
	// taken up, the near chunks - full lattice, collision - are the new
	// region's, or the body is put back on far land with nothing to stand on.
	// Otherwise the day's colours alone.
	if (World->Life().Region != 0u && World->Life().Region != Region_)
	{
		Build(World->Scene(), World->Climate(), World->Life().Region);
	}
	else
	{
		Repaint(World->Scene(), World->Climate());
	}
	// The fence follows the life: a crossing moves it to the new region.
	if (World->Life().Region != 0u && World->Life().Region != FencedRegion)
	{
		BuildFenceWalls(World->Scene(), World->Life().Region);
	}
	// The sun over the played region's centroid row, at the life's hour; the
	// equator is +Y of a row above the map's middle.
	const Vaelen::Scene::Ground& G = World->Scene();
	const Vaelen::View::LifeView& Life = World->Life();
	uint32 Row = G.Height / 2u;
	for (const Vaelen::View::RegionView& R : World->World().Regions)
	{
		if (R.Index == (Life.Region != 0u ? Life.Region : 1u) && G.Width != 0u)
		{
			Row = R.CentroidTile / G.Width;
			break;
		}
	}
	// The walk's sun never stands under a quarter of the waking day (S5,
	// 2026-12-10): a day turned opens at its first hour, the sun on the
	// horizon and the walk in the night's light, which the sitting took for
	// a broken renderer. For the eye only - the life's hours, the kernel's
	// sun and every digest of them are untouched; the HUD still counts the
	// hours from the first.
	Vaelen::View::LifeView Seen = Life;
	if (Seen.Awake != 0u && Seen.Spent < Seen.Awake / 4u)
	{
		Seen.Spent = Seen.Awake / 4u;
	}
	for (TActorIterator<AVaelenSky> It(Level); It; ++It)
	{
		It->Aim(Vaelen::Scene::SunOfLife(Row, G.Height, World->Climate().Day, Seen), 2u * Row < G.Height);
		It->Recapture();
	}
}
