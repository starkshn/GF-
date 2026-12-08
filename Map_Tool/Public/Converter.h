#pragma once

struct aiNode;
struct aiScene;

#pragma push_macro("new")
#undef new
#include "assimp/Importer.hpp"
#pragma pop_macro("new")
#include "BaseObject.h"
#include "Model.h"
#include "AsTypes.h"
#include <array>
#include "XmlParser.h"
#include <filesystem>
#include "ToolDefines.h"


class Converter final : public Engine::BaseObject
{
	DECLARE_SINGLETON_ACCESS(Converter);

public:
	Converter();

public:
	void								ExportAssetFile(const _char* pModelFilePath, const _char* pModelExportPath, Model::TYPE eModelType, _fmatrix PreTransformMatrix);

	void								ExportAssetBonesToXML(const _char* pModelFilePath, const _char* pModelExportPath, Model::TYPE eModelType);


	void								ExportAnimToXML(const _char* pModelFilePath, const _char* pModelExportPath);


private:
	void								ReadBones(const aiNode* pAINode, _int iParentIndex, _fmatrix PreTransformMatrix);
	void								ReadBones(tinyxml2::XMLElement* pParent, const aiNode* pAINode, _int iParentIndex);

	_int								Get_BoneIndex(const _char* pBoneName);



private:
	const aiScene*						aiScene = nullptr;
	Assimp::Importer					importer;

private:
	_float4x4							preTransformMatrix = {};

private:
	wstring								modelPath = L"../Bin/Resources/Assets/Models/";
	wstring								texturePath = L"../Bin/Resources/Assets/Textures/";


private:
	vector<array<_char, MAX_PATH>>		bones;
	vector<AI_BONE_INFO>				boneInfos;


private:
	vector<_int>						bonesSizeCheck;
	unique_ptr<tinyxml2::XMLDocument>	docBone;
	tinyxml2::XMLElement*				boneRoot = nullptr;


private:
	unique_ptr<tinyxml2::XMLDocument>	docAnim;
	tinyxml2::XMLElement*				rootAnim = nullptr;



private:
	_bool								trans = false;

private:
public:
	~Converter() override;
};

