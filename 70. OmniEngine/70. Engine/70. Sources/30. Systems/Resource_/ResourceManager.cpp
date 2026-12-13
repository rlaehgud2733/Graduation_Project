#include "ResourceManager.h"

#include <35. Lows/Graphics_/20. Resources_/Geometry_/GeometryHelper.h>
#include "35. Lows/Graphics_/20. Resources_/Geometry_/Geometry.h"
#include "35. Lows/Graphics_/20. Resources_/Buffers_/Vertex_/VertexBuffer.h"
#include "35. Lows/Graphics_/20. Resources_/Buffers_/Index_/IndexBuffer.h"
#include "35. Lows/Graphics_/20. Resources_/Buffers_/Constants_/ConstantBuffer.h"
#include "35. Lows/Graphics_/20. Resources_/Texture_/Texture.h"
#include "35. Lows/Graphics_/20. Resources_/Shaders_/Vertex_/VertexShader.h"
#include "35. Lows/Graphics_/20. Resources_/Shaders_/Pixel_/PixelShader.h"
#include <25. Objects/35. Resources_/Mesh_/Mesh.h>
#include "25. Objects/35. Resources_/ShaderBundle_/ShaderBundle.h"
#include "25. Objects/35. Resources_/Material_/Material.h"
#include <25. Objects/35. Resources_/Animation_/Animation.h>
#include <35. Lows/Audios_/Sound.h>
#include <35. Lows/Graphics_/20. Resources_/Datas_/Datas.h>


ENGINE_BEGIN
void ResourceManager::Init()
{
	CreateBasicFixedBuffers();

	CreateBasicFlowableBuffers();

	CreateBasicTexture();

	CreateBasicAnimation();

	CreateBasicVertexShaders();

	CreateBasicPixelShaders();

	CreateBasicMesh();

	CreateBasicShader();

	LoadMaterials();          // ◀ 추가: 저장된 Material 먼저
	CreateBasicMaterial();    // 저장된 것이 없는 키만 기본값으로 채움

	CreateBasicSound();
}

void ResourceManager::CreateVertexBuffer(const STRINGS::UTFString& key, const SMART_PTRS::WeakPtr<Geometry>& geometry)
{
	if (!geometry->GetBasicVertices().empty())
	{
		SMART_PTRS::UniquePtr<C_VertexBuffer> basicVertexBuffer{ Val<OverloadTag> };
		basicVertexBuffer->Create(geometry->GetBasicVertices());
		Assigned(key + "Basic", Move(basicVertexBuffer));
	}

	if (!geometry->GetColorVertices().empty())
	{
		SMART_PTRS::UniquePtr<C_VertexBuffer> colorVertexBuffer{ Val<OverloadTag> };
		colorVertexBuffer->Create(geometry->GetColorVertices());
		Assigned(key + "Color", Move(colorVertexBuffer));
	}

	if (!geometry->GetAnimVertices().empty())
	{
		SMART_PTRS::UniquePtr<C_VertexBuffer> animVertexBuffer{ Val<OverloadTag> };
		animVertexBuffer->Create(geometry->GetAnimVertices());
		Assigned(key + "Anim", Move(animVertexBuffer));
	}
}

void ResourceManager::CreateVertexBuffer(STRINGS::UTFString&& key, const SMART_PTRS::WeakPtr<Geometry>& geometry)
{
	if (!geometry->GetBasicVertices().empty())
	{
		SMART_PTRS::UniquePtr<C_VertexBuffer> basicVertexBuffer{ Val<OverloadTag> };
		basicVertexBuffer->Create(geometry->GetBasicVertices());
		Assigned(key + "Basic", Move(basicVertexBuffer));
	}

	if (!geometry->GetColorVertices().empty())
	{
		SMART_PTRS::UniquePtr<C_VertexBuffer> colorVertexBuffer{ Val<OverloadTag> };
		colorVertexBuffer->Create(geometry->GetColorVertices());
		Assigned(key + "Color", Move(colorVertexBuffer));
	}

	if (!geometry->GetAnimVertices().empty())
	{
		SMART_PTRS::UniquePtr<C_VertexBuffer> animVertexBuffer{ Val<OverloadTag> };
		animVertexBuffer->Create(geometry->GetAnimVertices());
		Assigned(move(key) + "Anim", Move(animVertexBuffer));
	}
}

void ResourceManager::CreateIndexBuffer(const STRINGS::UTFString& key, const SMART_PTRS::WeakPtr<Geometry>& geometry)
{
	if (!geometry->GetInt32Indices().empty())
	{
		SMART_PTRS::UniquePtr<C_IndexBuffer> int8IndexBuffer{ Val<OverloadTag> };
		int8IndexBuffer->Create(geometry->GetInt8Indices());
		Assigned(key, Move(int8IndexBuffer));
	}

	else if (!geometry->GetInt16Indices().empty())
	{
		SMART_PTRS::UniquePtr<C_IndexBuffer> int16IndexBuffer{ Val<OverloadTag> };
		int16IndexBuffer->Create(geometry->GetInt16Indices());
		Assigned(key, Move(int16IndexBuffer));
	}

	else if (!geometry->GetInt8Indices().empty())
	{
		SMART_PTRS::UniquePtr<C_IndexBuffer> int32IndexBuffer{ Val<OverloadTag> };
		int32IndexBuffer->Create(geometry->GetInt32Indices());
		Assigned(key, Move(int32IndexBuffer));
	}
}

void ResourceManager::CreateIndexBuffer(STRINGS::UTFString&& key, const SMART_PTRS::WeakPtr<Geometry>& geometry)
{
	if (!geometry->GetInt8Indices().empty())
	{
		SMART_PTRS::UniquePtr<C_IndexBuffer> int8IndexBuffer{ Val<OverloadTag> };
		int8IndexBuffer->Create(geometry->GetInt8Indices());
		Assigned(move(key), Move(int8IndexBuffer));
	}

	else if (!geometry->GetInt16Indices().empty())
	{
		SMART_PTRS::UniquePtr<C_IndexBuffer> int16IndexBuffer{ Val<OverloadTag> };
		int16IndexBuffer->Create(geometry->GetInt16Indices());
		Assigned(move(key), Move(int16IndexBuffer));
	}

	else if (!geometry->GetInt32Indices().empty())
	{
		SMART_PTRS::UniquePtr<C_IndexBuffer> int32IndexBuffer{ Val<OverloadTag> };
		int32IndexBuffer->Create(geometry->GetInt32Indices());
		Assigned(move(key), Move(int32IndexBuffer));
	}
}

void ResourceManager::CreateBasicFixedBuffers()
{
	// Quad
	SMART_PTRS::UniquePtr<Geometry> quadGeometry = GeometryHelper::CreateQuad();
	CreateVertexBuffer("Quad", quadGeometry);
	CreateIndexBuffer("Quad", quadGeometry);

	// Cube
	SMART_PTRS::UniquePtr<Geometry> cubeGeometry = GeometryHelper::CreateCube();
	CreateVertexBuffer("Cube", cubeGeometry);
	CreateIndexBuffer("Cube", cubeGeometry);

	// Sphere
	SMART_PTRS::UniquePtr<Geometry> sphereGeometry = GeometryHelper::CreateSphere();
	CreateVertexBuffer("Sphere", sphereGeometry);
	CreateIndexBuffer("Sphere", sphereGeometry);

	// Grid
	SMART_PTRS::UniquePtr<Geometry> gridGeometry = GeometryHelper::CreateGrid(256, 256);
	CreateVertexBuffer("Grid", gridGeometry);
	CreateIndexBuffer("Grid", gridGeometry);
}

void ResourceManager::CreateBasicFlowableBuffers()
{
	// WorldConstant
	SMART_PTRS::UniquePtr<ConstantBuffer> worldConstantBuffer{ Val<OverloadTag> };
	worldConstantBuffer->Create<WorldConstant>();
	Assigned("World", Move(worldConstantBuffer));

	// SceneCameraConstant
	SMART_PTRS::UniquePtr<ConstantBuffer> sceneCameraConstantBuffer{ Val<OverloadTag> };
	sceneCameraConstantBuffer->Create<SceneCameraConstant>();
	Assigned("SceneCamera", Move(sceneCameraConstantBuffer));

	// SceneCameraConstant
	SMART_PTRS::UniquePtr<ConstantBuffer> animation2DConstantBuffer{ Val<OverloadTag> };
	animation2DConstantBuffer->Create<Animation2DConstant>();
	Assigned("Animation2D", Move(animation2DConstantBuffer));
}

void ResourceManager::CreateBasicTexture()
{
	namespace fs = std::filesystem;

	const fs::path root{ STRINGS::ToWide(STRINGS::UTFString{ TexturesPath }) };   // UTFCharsView → UTFString → 와이드 변환 가정

	for (const auto& entry : fs::recursive_directory_iterator(root))
	{
		if (!entry.is_regular_file())
			continue;

		// LoadFromWICFile이 읽을 수 있는 형식만
		std::string ext = entry.path().extension().string();
		std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
		if (ext != ".png" && ext != ".jpg" && ext != ".jpeg" && ext != ".bmp" && ext != ".tif" && ext != ".tiff")
			continue;

		fs::path relative = entry.path().lexically_relative(root);
		std::string fileName = relative.generic_string();                              // 예: "Player.png", "Sub/Name.png"
		std::string key = fs::path(relative).replace_extension().generic_string();     // 예: "Player", "Sub/Name" (키 = 파일 이름)

		STRINGS::UTFString keyStr{ key.c_str() };                                      // const char* → UTFString 생성 가정
		if (Get<Texture>(keyStr))                                                      // 같은 키가 이미 있으면 다시 로드하지 않음
			continue;

		SMART_PTRS::UniquePtr<Texture> tex{ Val<OverloadTag> };
		tex->Create(STRINGS::UTFString{ fileName.c_str() });                           // TexturesPath 기준 상대 경로
		Assigned(keyStr, Move(tex));
	}
}

void ResourceManager::CreateBasicAnimation()
{
	const auto& playerTex = Get<Texture>("Player");

	SMART_PTRS::UniquePtr<Animation> playerIdle{ Val<OverloadTag> };
	playerIdle->SetName("PlayerIdle");
	playerIdle->_texture = playerTex;
	playerIdle->_keyframes.push_back({ {0.f, 30.f}, {274.f, 274.f}, {0.4f} });
	playerIdle->_keyframes.push_back({ {350.f, 30.f}, {280.f, 274.f}, {0.4f} });
	playerIdle->_keyframes.push_back({ {700.f, 30.f}, {284.f, 274.f}, {0.4f} });
	playerIdle->_loop = true;
	Assigned("PlayerIdle", Move(playerIdle));

	SMART_PTRS::UniquePtr<Animation> playerWalk{ Val<OverloadTag> };
	playerWalk->SetName("PlayerWalk");
	playerWalk->_texture = playerTex;
	playerWalk->_keyframes.push_back({ {0.f, 350.f}, {276.f, 235.f}, {0.3f} });
	playerWalk->_keyframes.push_back({ {350.f, 350.f}, {188.f, 263.f}, {0.3f} });
	playerWalk->_keyframes.push_back({ {700.f, 350.f}, {274.f, 235.f}, {0.3f} });
	playerWalk->_keyframes.push_back({ {1050.f, 350.f}, {290.f, 231.f}, {0.3f} });
	playerWalk->_loop = true;
	Assigned("PlayerWalk", Move(playerWalk));

	SMART_PTRS::UniquePtr<Animation> playerJump{ Val<OverloadTag> };
	playerJump->SetName("PlayerJump");
	playerJump->_texture = playerTex;
	playerJump->_keyframes.push_back({ {0.f, 700.f}, {732.f, 549.f}, {1.f} });
	playerJump->_loop = false;
	Assigned("PlayerJump", Move(playerJump));

	SMART_PTRS::UniquePtr<Animation> playerAttack{ Val<OverloadTag> };
	playerAttack->SetName("PlayerAttack");
	playerAttack->_texture = playerTex;
	playerAttack->_keyframes.push_back({ {750.f, 700.f}, {469.f, 261.f}, {0.3f} });
	playerAttack->_keyframes.push_back({ {1250.f, 700.f}, {693.f, 512.f}, {0.45f} });
	playerAttack->_loop = false;
	Assigned("PlayerAttack", Move(playerAttack));

	SMART_PTRS::UniquePtr<Animation> playerSkill{ Val<OverloadTag> };
	playerSkill->SetName("PlayerSkill");
	playerSkill->_texture = playerTex;
	playerSkill->_keyframes.push_back({ {0.f, 1200.f}, {624.f, 535.f}, {0.15f} });
	playerSkill->_keyframes.push_back({ {1425.f, 0.f}, {541.f, 647.f}, {0.15f} });
	playerSkill->_keyframes.push_back({ {750.f, 1000.f}, {569.f, 641.f}, {0.15f} });
	playerSkill->_keyframes.push_back({ {1150.f, 1100.f}, {884.f, 990.f}, {0.1f} });
	playerSkill->_loop = false;
	Assigned("PlayerSkill", Move(playerSkill));

	SMART_PTRS::UniquePtr<Animation> playerSkillEffect{ Val<OverloadTag> };
	playerSkillEffect->SetName("PlayerSkillEffect");
	playerSkillEffect->_texture = Get<Texture>("PlayerSkillEffect");
	playerSkillEffect->_keyframes.push_back({ {0.f, 0.f}, {323.f, 114.f},      {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {350.f, 0.f}, {413.f, 280.f},    {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {800.f, 0.f}, {477.f, 280.f},    {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {1300.f, 0.f}, {477.f, 437.f},   {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {1800.f, 0.f}, {477.f, 292.f},   {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {0.f, 300.f}, {510.f, 294.f},    {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {500.f, 300.f}, {497.f, 295.f},  {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {1050.f, 300.f}, {479.f, 296.f}, {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {1600.f, 300.f}, {468.f, 216.f}, {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {0.f, 600.f}, {452.f, 201.f},    {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {500.f, 600.f}, {457.f, 197.f},  {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {1050.f, 600.f}, {456.f, 199.f}, {0.05f} });
	playerSkillEffect->_keyframes.push_back({ {1550.f, 600.f}, {417.f, 182.f}, {0.05f} });
	playerSkillEffect->_loop = false;
	Assigned("PlayerSkillEffect", Move(playerSkillEffect));

	SMART_PTRS::UniquePtr<Animation> octopus{ Val<OverloadTag> };
	octopus->SetName("Octopus");
	octopus->_texture = Get<Texture>("Octopus");
	octopus->_keyframes.push_back({ {0.f, 0.f}, {46.f, 52.f}, {0.3f} });
	octopus->_keyframes.push_back({ {100.f, 0.f}, {46.f, 52.f}, {0.3f} });
	octopus->_keyframes.push_back({ {200.f, 0.f}, {48.f, 52.f}, {0.3f} });
	octopus->_keyframes.push_back({ {300.f, 0.f}, {50.f, 52.f}, {0.3f} });
	octopus->_keyframes.push_back({ {400.f, 0.f}, {48.f, 52.f}, {0.3f} });
	octopus->_loop = true;
	Assigned("Octopus", Move(octopus));

	SMART_PTRS::UniquePtr<Animation> octopusDead{ Val<OverloadTag> };
	octopusDead->SetName("OctopusDead");
	octopusDead->_texture = Get<Texture>("Octopus");
	octopusDead->_keyframes.push_back({ {200.f, 0.f}, {48.f, 52.f}, {0.3f} });
	octopusDead->_loop = false;
	Assigned("OctopusDead", Move(octopusDead));
}

void ResourceManager::CreateBasicSound()
{
	SMART_PTRS::UniquePtr<Sound> backgroundSound{ Val<OverloadTag> };
	backgroundSound->Create("BadGuys.mp3", true);
	Assigned("BackGround", Move(backgroundSound));

	SMART_PTRS::UniquePtr<Sound> title{ Val<OverloadTag> };
	title->Create("Title.mp3", true);
	Assigned("Title", Move(title));

	SMART_PTRS::UniquePtr<Sound> playerJump{ Val<OverloadTag> };
	playerJump->Create("PlayerJump.mp3", false);
	Assigned("PlayerJump", Move(playerJump));

	SMART_PTRS::UniquePtr<Sound> playerAttack{ Val<OverloadTag> };
	playerAttack->Create("PlayerAttack.mp3", false);
	Assigned("PlayerAttack", Move(playerAttack));

	SMART_PTRS::UniquePtr<Sound> playerSkillSound{ Val<OverloadTag> };
	playerSkillSound->Create("PlayerSkillSound.mp3", false);
	Assigned("PlayerSkillSound", Move(playerSkillSound));

	SMART_PTRS::UniquePtr<Sound> playerSkillHitSound{ Val<OverloadTag> };
	playerSkillHitSound->Create("PlayerSkillHitSound.mp3", false);
	Assigned("PlayerSkillHitSound", Move(playerSkillHitSound));

	SMART_PTRS::UniquePtr<Sound> monsterDieSound{ Val<OverloadTag> };
	monsterDieSound->Create("MonsterDie.mp3", false);
	Assigned("MonsterDie", Move(monsterDieSound));
}

void ResourceManager::CreateBasicVertexShaders()
{
	// Standard
	SMART_PTRS::UniquePtr<C_VertexShader> standardVertexShader{ Val<OverloadTag> };
	standardVertexShader->Create("Standard.hlsl", "VS", "vs_5_0");
	Assigned("Standard", Move(standardVertexShader));

	SMART_PTRS::UniquePtr<C_VertexShader> animation2DVertexShader{ Val<OverloadTag> };
	animation2DVertexShader->Create("Standard.hlsl", "VS_Animation2D", "vs_5_0");
	Assigned("Animation2D", Move(animation2DVertexShader));

	// StandardInstancing
	SMART_PTRS::UniquePtr<C_VertexShader> standardInstancingVertexShader{ Val<OverloadTag> };
	standardInstancingVertexShader->Create("Standard.hlsl", "VS_Instancing", "vs_5_0");
	Assigned("Standard_Instancing", Move(standardInstancingVertexShader));
}

void ResourceManager::CreateBasicPixelShaders()
{
	// Standard
	SMART_PTRS::UniquePtr<C_PixelShader> standardPixelShader{ Val<OverloadTag> };
	standardPixelShader->Create("Standard.hlsl", "PS", "ps_5_0");
	Assigned("Standard", Move(standardPixelShader));
}

void ResourceManager::CreateBasicMesh()
{
	// Quad
	SMART_PTRS::UniquePtr<Mesh> quadMesh{ Val<OverloadTag> };
	quadMesh->SetName("Quad");
	quadMesh->SetVertexBuffers({ Get<C_VertexBuffer>("QuadBasic") });
	quadMesh->SetIndexBuffer(Get<C_IndexBuffer>("Quad"));
	Assigned("Quad", Move(quadMesh));

	// Cube
	SMART_PTRS::UniquePtr<Mesh> cubeMesh{ Val<OverloadTag> };
	cubeMesh->SetVertexBuffers({ Get<C_VertexBuffer>("CubeBasic") });
	cubeMesh->SetIndexBuffer(Get<C_IndexBuffer>("Cube"));
	Assigned("Cube", Move(cubeMesh));

	// Sphere
	SMART_PTRS::UniquePtr<Mesh> sphereMesh{ Val<OverloadTag> };
	sphereMesh->SetVertexBuffers({ Get<C_VertexBuffer>("SphereBasic") });
	sphereMesh->SetIndexBuffer(Get<C_IndexBuffer>("Sphere"));
	Assigned("Sphere", Move(sphereMesh));

	// Grid
	SMART_PTRS::UniquePtr<Mesh> gridMesh{ Val<OverloadTag> };
	gridMesh->SetVertexBuffers({ Get<C_VertexBuffer>("GridBasic") });
	gridMesh->SetIndexBuffer(Get<C_IndexBuffer>("Grid"));
	Assigned("Grid", Move(gridMesh));

	// _engineResources[HashHelper::GetEnum(HashType::EngineResource, ToHashCode<Mesh>())]["Grid"] = Move(gridMesh);
}

void ResourceManager::CreateBasicShader()
{
	// Standard
	SMART_PTRS::UniquePtr<C_ShaderBundle> standard{ Val<OverloadTag> };
	standard->SetName("Standard");
	standard->SetVertexShader(Get<C_VertexShader>("Standard"));
	standard->SetPixelShader(Get<C_PixelShader>("Standard"));
	Assigned("Standard", Move(standard));

	// Animation2D
	SMART_PTRS::UniquePtr<C_ShaderBundle> animation2D{ Val<OverloadTag> };
	animation2D->SetName("Animation2D");
	animation2D->SetVertexShader(Get<C_VertexShader>("Animation2D"));
	animation2D->SetPixelShader(Get<C_PixelShader>("Standard"));
	Assigned("Animation2D", Move(animation2D));

	// StandardInstancing
	SMART_PTRS::UniquePtr<C_ShaderBundle> standardInstancing{ Val<OverloadTag> };
	standardInstancing->SetVertexShader(Get<C_VertexShader>("StandardInstancing"));
	standardInstancing->SetPixelShader(Get<C_PixelShader>("StandardInstancing"));
	Assigned("StandardInstancing", Move(standardInstancing));
}

void ResourceManager::CreateBasicMaterial()
{
	auto create = [](const STRINGS::UTFString& key, const char* texture, const char* shader)
		{
			if (Get<Material>(key))   // 이미 저장된 Material이 있으면 그것을 사용
				return;

			SMART_PTRS::UniquePtr<Material> material{ Val<OverloadTag> };
			material->SetName(key);
			material->SetTexture(texture, Get<Texture>(texture));
			material->SetHighShader(shader, Get<C_ShaderBundle>(shader));
			Assigned(key, Move(material));
		};

	create("Standard", "FirstTexture", "Standard");
	create("RactangleCollider", "EmptyRactangle", "Standard");
	create("Veigar", "Veigar", "Standard");
	create("Title", "Title", "Standard");
	create("Player", "Player", "Animation2D");
	create("PlayerSkillEffect", "PlayerSkillEffect", "Animation2D");
	create("Octopus", "Octopus", "Animation2D");
	create("BackGround", "FallCaution", "Standard");
}


void ResourceManager::Save()
{
	tinyxml2::XMLDocument document;

	auto root = document.NewElement("ResourceManager");
	document.LinkEndChild(root);

	for (const auto& pair : _engineResources[HashHelper::GetEnum(HashType::EngineResource, REFLECTION::Name<Material>())])
	{
		// 요소 이름은 고정("Material"), 키는 속성으로 저장 (이름에 공백이 있어도 안전)
		auto node = document.NewElement("Material");
		node->SetAttribute("Key", pair.first.data());
		pair.second->Save(node);
		root->LinkEndChild(node);
	}

	ASSERT(document.SaveFile((ResourcesPath + "ResourceManagerData" + MetaDataExtension).data()) == tinyxml2::XMLError::XML_SUCCESS);
}

void ResourceManager::LoadMaterials()
{
	if (!DataTree::Load(ResourcesPath + "ResourceManagerData" + MetaDataExtension))
		return;   // 저장 파일이 없으면(첫 실행) 건너뜀

	DataTree root = DataTree::GetRoot();
	for (DataTree node = root.GetChild(); !node.IsEnd(); node = node.GetNext())
	{
		STRINGS::UTFString key = node.Get<STRINGS::UTFString>("Key");

		SMART_PTRS::UniquePtr<Material> material{ Val<OverloadTag> };
		material->Load(node);
		material->SetName(key);              // 이름 변경은 키만 바꾸므로, 로드할 때 키와 맞춤
		Assigned(key, Move(material));
	}
}

void ResourceManager::EngineUpdate()
{
	for (auto& engineResource : _engineResources)
	{
		for (auto& res : engineResource)
		{
			res.second->EngineUpdate();
		}
	}
}

DATA_STRUCTURES::Array<ResourceManager::KeyResourcePairs<BaseResource>, static_cast<int32>(BaseResourceType::Count)> ResourceManager::_baseResources;
DATA_STRUCTURES::Array<ResourceManager::KeyResourcePairs<EngineResource>, static_cast<int32>(EngineResourceType::Count)> ResourceManager::_engineResources;
ENGINE_END