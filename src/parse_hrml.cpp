#include "stdafx.h"
#include "parse_hrml.h"
#include "hrml_parser.h"
#include <filesystem>
#include <fstream>

namespace parse_hrml
{
class StdInStreamReader : public utils::hrml::stream_reader
{
public:
   StdInStreamReader(const size_t& N) : m_numberOfLines(N)
   {
   }

   std::optional<std::string> read_line() override
   {
      if (m_numberOfLines == 0)
      {
         return std::nullopt;
      }

      std::string line;
      std::getline(std::cin, line);
      return --m_numberOfLines, utils::trim(line);
   }

   void reset(const size_t& N)
   {
      m_numberOfLines = N;
   }

private:
   size_t m_numberOfLines;
};

class StdFileStreamReader : public utils::hrml::stream_reader
{
public:
   std::optional<std::string> read_line() override
   {
      if (std::getline(*m_fileStream, m_line))
      {
         return utils::trim(m_line);
      }

      return std::nullopt;
   }

   void open(const std::string& i_fileName)
   {
      m_fileStream = utils::make_unique<std::ifstream>(i_fileName);
   }

private:
   utils::unique_ptr<std::ifstream> m_fileStream;
   std::string m_line;
};

class HrmlProcessor : public utils::hrml::processor
{
public:
   void build_tag(const std::string& i_tagName) override
   {
      m_currentTag = i_tagName;
      if (!m_tags.empty())
      {
         m_tags.append(".");
      }
      m_tags.append(i_tagName);
   }

   void close_tag() override
   {
      m_tags.erase(std::find(m_tags.rbegin(), m_tags.rend(), '.').base(), m_tags.end());
      if (m_tags.empty())
      {
         m_currentTag.clear();
         return;
      }
      m_tags.pop_back();
      auto rFoundPos = std::find(m_tags.rbegin(), m_tags.rend(), '.');
      m_currentTag = std::string(rFoundPos.base(), m_tags.end());
   }

   void map_attribute(const std::string& i_attrName, const std::string& i_attrValue) override
   {
      std::string tags = m_tags;
      m_attributes[tags.append("~").append(i_attrName)] = i_attrValue;
   }

   void map_text(const std::string& i_text) override
   {

   }

   const std::string& get_current_tag() const override
   {
      return m_currentTag;
   }

   const std::string& querry_attribute(const std::string& i_querry) const
   {
      static const std::string notFoundStr = "Not Found!";
      auto foundIt = m_attributes.find(utils::trim(i_querry));
      if (foundIt == m_attributes.end())
      {
         return notFoundStr;
      }
      return foundIt->second;
   }

private:
   std::string m_tags;
   std::string m_currentTag;
   std::unordered_map<std::string, std::string> m_attributes;
};

void do_querry(const HrmlProcessor& processor, utils::hrml::stream_reader& reader)
{
   while (std::optional<std::string> optLine = reader.read_line())
   {
      const std::string& line = *optLine;
      std::cout << processor.querry_attribute(line) << std::endl;
   }
}

void Solution::run_tests()
{
   StdFileStreamReader reader;
   HrmlProcessor processor;
   utils::hrml::parser parser(processor);
   std::filesystem::path testPath("assets/parse_hrml");

   ASSERT_PLAIN_MSG(std::filesystem::exists(testPath) && std::filesystem::is_directory(testPath), "{} does not exist!", testPath.string());

   for (const auto& entry : std::filesystem::directory_iterator(testPath))
   {
      if (entry.is_directory()) continue;
      if (!entry.path().extension().string().ends_with("hrml")) continue;

      std::filesystem::path filePath(testPath/entry.path().filename());
      reader.open(filePath.string());
      parser.parse(reader).assertSuccess();

      if (!std::filesystem::exists(filePath.replace_extension("cqr"))) continue;

      reader.open(filePath.string());

      std::cout << "################# Begin Section: " << filePath.filename().string() << " #################" << std::endl;
      do_querry(processor, reader);
      std::cout << "################# End Section: " << filePath.filename().string() << " #################" << std::endl;
   }
}

utils::unique_ref<ISolution> make_solution()
{
   return utils::make_unique<Solution>();
}
}