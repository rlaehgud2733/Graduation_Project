/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/20. Serialization/20. DataTree/90. Externals/TinyXML2_/tinyxml2.h>
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/10. All/_.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/10. All/_.h>

VERITAS_BEGIN
class DataTree
{
private:
	/* CYCLES */
	DataTree(tinyxml2::XMLElement* tree) : _rawTree(tree) {}


public:
	/* UTILITIES */
	/* FIELDS */
	template<typename TField>
	TField Get(const STRINGS::UTFString& name) const
	{
		using allRemoved = RefCVRemoved<TField>;

		if constexpr (IsSame<STRINGS::UTFString, allRemoved>)
		{
			auto y = _rawTree->Attribute(name.data());
			return STRINGS::UTFString(_rawTree->Attribute(name.data()));
		}

		if constexpr (IsSame<int32, allRemoved>)
		{
			return static_cast<int32>(_rawTree->IntAttribute(name.data()));
		}

		if constexpr (IsSame<int64, allRemoved>)
		{
			return static_cast<int64>(_rawTree->Int64Attribute(name.data()));
		}

		if constexpr (IsSame<float, allRemoved>)
		{
			return static_cast<float>(_rawTree->FloatAttribute(name.data()));
		}

		if constexpr (IsSame<MATH::Vector2, allRemoved>)
		{
			DataTree vector(_rawTree->FirstChildElement(name.data()));
			return MATH::Vector2(vector.Get<float>("X"), vector.Get<float>("Y"));
		}

		if constexpr (IsSame<MATH::Vector3, allRemoved>)
		{
			DataTree vector(_rawTree->FirstChildElement(name.data()));
			return MATH::Vector3(vector.Get<float>("X"), vector.Get<float>("Y"), vector.Get<float>("Z"));
		}
	}

	template<typename TField>
	void Add(const STRINGS::UTFString& name, TField&& v)
	{
		using allRemoved = RefCVRemoved<TField>;

		if constexpr (IsSame<STRINGS::UTFString, allRemoved>)
			_rawTree->SetAttribute(name.data(), v.data());
	}


	/* Node */
	bool IsEnd() const
	{
		return _rawTree == nullptr;
	}

	DataTree GetNext() const
	{
		return DataTree(_rawTree->NextSiblingElement());
	}

	DataTree GetChild() const
	{
		return DataTree(_rawTree->FirstChildElement());
	}

    STRINGS::UTFString GetName() const
    {
        return _rawTree
            ? STRINGS::UTFString(_rawTree->Name())
            : STRINGS::UTFString{};
    }

	void LinkChild(const DataTree& tree)
	{
		_rawTree->LinkEndChild(tree._rawTree);
	}


	/* Root */
	static DataTree GetRoot()
	{
		return DataTree(_rawDocument.FirstChildElement());
	}

	static DataTree CreateRoot(const STRINGS::UTFString& name)
	{
		DataTree tree(_rawDocument.NewElement(name.data()));
		_rawDocument.LinkEndChild(tree._rawTree);
		return tree;
	}


	/* Persistence */
	static void Clear()
	{
		_rawDocument.Clear();
	}

	static bool Load(const STRINGS::UTFString& path)
	{
		tinyxml2::XMLError y = _rawDocument.LoadFile(path.data());

		if (y != tinyxml2::XML_SUCCESS)
		{
			auto x = _rawDocument.ErrorStr();
			auto y = _rawDocument.ErrorLineNum();
			int z = 1;
		}

		return _rawDocument.LoadFile(path.data()) == tinyxml2::XMLError::XML_SUCCESS;
	}

	static void Save(const STRINGS::UTFString& path)
	{
		_rawDocument.SaveFile(path.data());
	}


private:
	/* FIELDS */
	static inline tinyxml2::XMLDocument _rawDocument;
	tinyxml2::XMLElement* _rawTree;
};

/* Persistence */
class ISaveLoadable
{
public:
	virtual void Save(tinyxml2::XMLElement* current) const = 0;
	virtual void Load(const DataTree& current) = 0;

};
VERITAS_END