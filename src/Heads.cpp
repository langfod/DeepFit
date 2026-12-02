#include "Heads.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <set>
#include <sstream>

namespace
{
	std::vector<HeadProfile> g_heads;
	int                      g_gen = 0;
	std::mutex               g_seenLock;   // 1.2.1
	std::set<std::string>    g_seen;       // 1.2.1: face meshes DeepFit has looked at (lower case, '\\' separators)

	std::string trim(const std::string& s)
	{
		auto a = s.find_first_not_of(" \t\r\n");
		auto b = s.find_last_not_of(" \t\r\n");
		return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
	}
	std::string lower(std::string s)
	{
		for (auto& c : s)
			c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
		return s;
	}
	std::vector<std::string> list(const std::string& v)
	{
		std::vector<std::string> out;
		std::stringstream        ss(v);
		std::string              item;
		while (std::getline(ss, item, ',')) {
			item = lower(trim(item));
			if (!item.empty())
				out.push_back(item);
		}
		return out;
	}
	std::string fileName(std::string p)
	{
		for (auto& c : p)
			if (c == '/')
				c = '\\';
		auto s = p.find_last_of('\\');
		return lower(s == std::string::npos ? p : p.substr(s + 1));
	}

	// [Head] Name / Races / HeadMeshes / Sex, [Bones] "Bone Name = Kind, x, y, z"; the settings (any section, usually
	// [Settings]) are read by Config::loadFile
	bool readProfile(const std::filesystem::path& path, HeadProfile& h)
	{
		std::ifstream f(path);
		if (!f)
			return false;
		h.file = path.string();
		h.name = path.stem().string();
		std::string line, section;
		while (std::getline(f, line)) {
			auto hash = line.find_first_of(";#");
			if (hash != std::string::npos)
				line = line.substr(0, hash);
			line = trim(line);
			if (line.empty())
				continue;
			if (line.front() == '[' && line.back() == ']') {
				section = lower(trim(line.substr(1, line.size() - 2)));
				continue;
			}
			auto eq = line.find('=');
			if (eq == std::string::npos)
				continue;
			const std::string k = trim(line.substr(0, eq)), v = trim(line.substr(eq + 1));
			if (section == "head") {
				const std::string lk = lower(k);
				if (lk == "name")
					h.name = v;
				else if (lk == "races")
					h.races = list(v);
				else if (lk == "headmeshes")
					h.meshes = list(v);
				else if (lk == "jawdrop") {   // 0.4.6
					try { h.jawDrop = std::stof(v); } catch (...) {}
				} else if (lk == "jawphoneme") {   // 0.4.5
					static const char* kPh[] = { "aah", "bigaah", "bmp", "chjsh", "dst", "eee", "eh", "fv", "i", "k", "n", "oh", "oohq", "r", "th", "w" };
					const std::string ph = lower(v);
					for (int i = 0; i < 16; ++i)
						if (ph == kPh[i])
							h.jawPhoneme = i;
				} else if (lk == "jawbone") {   // 0.5.5
					h.jawBone = v;
				} else if (lk == "jawbonedeg") {
					try { h.jawBoneDeg = std::stof(v); } catch (...) {}
				} else if (lk == "upperlipat" || lk == "lowerlipat") {
					float*            dst = lk == "upperlipat" ? h.upperLipAt : h.lowerLipAt;
					std::stringstream ss(v);
					std::string       part;
					int               n = 0;
					while (n < 3 && std::getline(ss, part, ','))
						try { dst[n++] = std::stof(trim(part)); } catch (...) {}
					if (n == 3 && lk == "lowerlipat")
						h.hasLips = true;
				} else if (lk == "group") {   // 1.2.1
					h.group = v;
				} else if (lk == "custom") {   // 1.2.1
					const std::string s = lower(v);
					h.custom = s == "1" || s == "true" || s == "yes";
				} else if (lk == "hidden") {   // 0.5.7
					const std::string s = lower(v);
					h.hidden = s == "1" || s == "true" || s == "yes";
				} else if (lk == "sex") {
					const std::string s = lower(v);
					h.sex = s == "female" ? 1 : (s == "any" || s == "both") ? -1 : 0;
				}
			} else if (section == "rig") {   // 1.1
				if (lower(k) == "units") {
					try { h.rigUnits = std::max(0.5f, std::stof(v)); } catch (...) {}
					continue;
				}
				RigBone b;
				b.name = k;
				std::stringstream ss(v);
				std::string       part;
				int               n = 0;
				while (n < 3 && std::getline(ss, part, ','))
					try { b.at[n++] = std::stof(trim(part)); } catch (...) {}
				if (n == 3)
					h.rig.push_back(b);
			} else if (section == "bones") {
				HeadBone b;
				b.name = k;
				std::stringstream ss(v);
				std::string       part;
				std::vector<std::string> parts;
				while (std::getline(ss, part, ','))
					parts.push_back(trim(part));
				if (parts.size() < 4)
					continue;
				b.kind = parts[0];
				try {
					b.x = std::stof(parts[1]);
					b.y = std::stof(parts[2]);
					b.z = std::stof(parts[3]);
				} catch (...) {
					continue;
				}
				h.bones.push_back(b);
			}
		}
		return true;
	}
}

namespace Heads
{
	const char* Dir() { return "Data/SKSE/Plugins/DeepFit/Heads"; }

	std::vector<HeadProfile>& All() { return g_heads; }
	int                       Generation() { return g_gen; }

	void Load()
	{
		std::vector<HeadProfile> heads;
		std::error_code          ec;
		if (std::filesystem::is_directory(Dir(), ec)) {
			std::vector<std::filesystem::path> files;
			for (auto& e : std::filesystem::directory_iterator(Dir(), ec))
				if (e.is_regular_file() && lower(e.path().extension().string()) == ".ini")
					files.push_back(e.path());
			std::sort(files.begin(), files.end());
			for (auto& p : files) {
				HeadProfile h;
				if (!readProfile(p, h))
					continue;
				// its settings: the main set (or the women's, for a woman's head), then its own per-head ones over it
				h.cfg = h.sex == 1 ? Config::female() : Config::get();
				h.cfg.isFemale = false;
				h.cfg.ownFile = h.file;
				h.cfg.loadFile(h.file, true);
				// 1.2.1: its folder in the menu - as the file says, or from its name
				if (h.custom)
					h.group = Heads::kGroupCustom;
				else if (h.group.empty()) {
					const std::string n = lower(h.name + " " + p.filename().string());
					h.group = n.find("high poly head") != std::string::npos ? Heads::kGroupHPH :
					          n.find("vanilla") != std::string::npos        ? Heads::kGroupGame :
					                                                          Heads::kGroupOther;
				}
				SPDLOG_INFO("DeepFit: head profile \"{}\" ({} races, {} head meshes, {} bones) from {}", h.name, h.races.size(), h.meshes.size(), h.bones.size(),
					p.filename().string());
				heads.push_back(std::move(h));
			}
		}
		g_heads = std::move(heads);
		++g_gen;
	}

	int Find(const std::string& raceEditorID, const std::string& headMesh, bool female)
	{
		const std::string race = lower(raceEditorID), mesh = fileName(headMesh);
		// 1.1: a HeadMeshes entry with a folder in it ("character assets\malehead.nif") matches the end of the mesh's path -
		// and wins over a bare file name, so the game's own malehead.nif and High Poly Head's are told apart
		{
			std::string path = lower(headMesh);
			for (auto& c : path)
				if (c == '/')
					c = '\\';
			for (int i = 0; i < static_cast<int>(g_heads.size()); ++i) {
				const auto& h = g_heads[i];
				if (h.sex != -1 && h.sex != (female ? 1 : 0))
					continue;
				for (auto m : h.meshes) {
					for (auto& c : m)
						if (c == '/')
							c = '\\';
					if (m.find('\\') == std::string::npos || m.size() > path.size())
						continue;
					if (path.compare(path.size() - m.size(), m.size(), m) == 0 && (path.size() == m.size() || path[path.size() - m.size() - 1] == '\\'))
						return i;
				}
			}
		}
		int               byRace = -1;
		for (int i = 0; i < static_cast<int>(g_heads.size()); ++i) {
			const auto& h = g_heads[i];
			if (h.sex != -1 && h.sex != (female ? 1 : 0))
				continue;
			// a head mesh named in the profile wins (custom races that use that head), then the race
			if (!mesh.empty() && std::find(h.meshes.begin(), h.meshes.end(), mesh) != h.meshes.end())
				return i;
			if (byRace < 0 && !race.empty() && (std::find(h.races.begin(), h.races.end(), race) != h.races.end() ||
			                                       std::find(h.races.begin(), h.races.end(), "*") != h.races.end()))
				byRace = i;
		}
		return byRace;
	}

	void SyncAll()
	{
		for (auto& h : g_heads) {
			const auto mine = h.cfg.keyValues(true);
			const std::string file = h.cfg.ownFile;
			h.cfg = h.sex == 1 ? Config::female() : Config::get();
			h.cfg.isFemale = false;
			h.cfg.ownFile = file;
			for (auto& [k, v] : mine)
				h.cfg.applyKey(k, v);
		}
	}
	// 1.2.1 ---------------------------------------------------------------------------------------------------------------
	namespace
	{
		std::string normPath(std::string p)
		{
			p = lower(trim(p));
			for (auto& c : p)
				if (c == '/')
					c = '\\';
			if (p.rfind("meshes\\", 0) == 0)
				p = p.substr(7);
			return p;
		}
		// does a profile already cover this head? (a custom one by its mesh; an official one by a mesh with a folder in it,
		// or by its bare file name when every race of the head is one of the profile's)
		bool covered(const std::string& path, const std::vector<std::string>& races, int sex)
		{
			const std::string name = fileName(path);
			for (const auto& h : g_heads) {
				if (h.sex != -1 && sex != -1 && h.sex != sex)
					continue;
				for (auto m : h.meshes) {
					for (auto& c : m)
						if (c == '/')
							c = '\\';
					const bool folder = m.find('\\') != std::string::npos;
					const bool hit = folder ? (m.size() <= path.size() && path.compare(path.size() - m.size(), m.size(), m) == 0) : m == name;
					if (!hit)
						continue;
					if (h.custom || folder)
						return true;
					const bool any = std::find(h.races.begin(), h.races.end(), "*") != h.races.end();
					if (any || std::all_of(races.begin(), races.end(), [&](const std::string& r) { return std::find(h.races.begin(), h.races.end(), r) != h.races.end(); }))
						return true;
				}
			}
			return false;
		}
		std::string safeName(const std::string& s)
		{
			std::string o;
			for (char c : s)
				o += (std::isalnum(static_cast<unsigned char>(c)) || c == ' ' || c == '-' || c == '_') ? c : '_';
			return o.empty() ? std::string("head") : o;
		}
	}

	std::vector<std::string> Groups()
	{
		std::vector<std::string> out{ kGroupHPH, kGroupGame };
		for (const auto& h : g_heads)
			if (!h.hidden && h.group != kGroupCustom && std::find(out.begin(), out.end(), h.group) == out.end())
				out.push_back(h.group);
		out.push_back(kGroupCustom);
		return out;
	}

	void NoteSeen(const std::string& headMesh)
	{
		if (headMesh.empty())
			return;
		std::lock_guard lk(g_seenLock);
		g_seen.insert(normPath(headMesh));
	}

	std::vector<HeadCandidate> Unsupported()
	{
		std::vector<HeadCandidate> out;
		auto*                      dh = RE::TESDataHandler::GetSingleton();
		if (!dh)
			return out;
		std::map<std::string, HeadCandidate> byKey;
		for (auto* hp : dh->GetFormArray<RE::BGSHeadPart>()) {
			if (!hp || hp->type.get() != RE::BGSHeadPart::HeadPartType::kFace)
				continue;
			const char* model = hp->GetModel();
			if (!model || !*model)
				continue;
			const std::string path = normPath(model);
			const bool        male = hp->flags.any(RE::BGSHeadPart::Flag::kMale), female = hp->flags.any(RE::BGSHeadPart::Flag::kFemale);
			const int         sex = female && !male ? 1 : (female && male ? -1 : 0);
			std::vector<std::string> races;
			if (hp->validRaces)
				for (auto* f : hp->validRaces->forms)
					if (auto* r = f ? f->As<RE::TESRace>() : nullptr; r && r->GetFormEditorID() && *r->GetFormEditorID()) {
						const std::string ed = lower(r->GetFormEditorID());
						if (std::find(races.begin(), races.end(), ed) == races.end())
							races.push_back(ed);
					}
			if (races.empty() || covered(path, races, sex))
				continue;
			auto& c = byKey[path + "|" + std::to_string(sex)];
			if (c.mesh.empty()) {
				c.mesh = path;
				c.sex = sex;
				c.name = hp->formEditorID.c_str() && *hp->formEditorID.c_str() ? hp->formEditorID.c_str() : fileName(path);
			}
			for (auto& r : races)
				if (std::find(c.races.begin(), c.races.end(), r) == c.races.end())
					c.races.push_back(r);
		}
		{
			std::lock_guard lk(g_seenLock);
			for (auto& [k, c] : byKey) {
				for (const auto& s : g_seen)
					if (s.size() >= c.mesh.size() && s.compare(s.size() - c.mesh.size(), c.mesh.size(), c.mesh) == 0)
						c.seen = true;
				out.push_back(c);
			}
		}
		std::sort(out.begin(), out.end(), [](const HeadCandidate& a, const HeadCandidate& b) {
			if (a.seen != b.seen)
				return a.seen;
			return lower(a.name) < lower(b.name);
		});
		return out;
	}

	bool AddCustom(const HeadCandidate& c, std::string& file)
	{
		std::error_code ec;
		std::filesystem::create_directories(Dir(), ec);
		std::filesystem::path p = std::filesystem::path(Dir()) / ("Custom - " + safeName(c.name) + (c.sex == 1 ? " (women)" : "") + ".ini");
		for (int n = 2; std::filesystem::exists(p, ec) && n < 100; ++n)
			p = std::filesystem::path(Dir()) / ("Custom - " + safeName(c.name) + " " + std::to_string(n) + ".ini");
		std::ofstream f(p);
		if (!f)
			return false;
		std::string races;
		for (auto& r : c.races)
			races += (races.empty() ? "" : ", ") + r;
		f << "; DeepFit head profile - a custom head added from the DeepFit menu (\"Add a custom head\" at the bottom of each page).\n"
		  << "; It starts with the main settings (the women's for a woman's head) and keeps its own once you change them.\n"
		  << "; DeepFit fits the bones the head has (High Poly Head's mouth bones or the same names); delete it from the menu to drop it.\n\n"
		  << "[Head]\n"
		  << "Name = " << c.name << "\n"
		  << "Group = " << kGroupCustom << "\n"
		  << "Custom = 1\n"
		  << "Races = " << races << "\n"
		  << "HeadMeshes = " << c.mesh << "\n"
		  << "Sex = " << (c.sex == 1 ? "female" : c.sex == -1 ? "both" : "male") << "\n\n"
		  << "[Bones]\n\n"
		  << "[Settings]\n";
		file = p.string();
		SPDLOG_INFO("DeepFit: custom head \"{}\" added ({} races) - {}", c.name, c.races.size(), p.filename().string());
		return true;
	}

	bool DeleteCustom(const std::string& file)
	{
		HeadProfile h;
		if (!readProfile(file, h) || !h.custom)   // never an official one
			return false;
		std::error_code ec;
		const bool      ok = std::filesystem::remove(file, ec);
		SPDLOG_INFO("DeepFit: custom head \"{}\" {}", h.name, ok ? "deleted" : "could not be deleted");
		return ok;
	}
}
