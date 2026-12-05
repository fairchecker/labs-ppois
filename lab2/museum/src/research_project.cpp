#include "museum/research_project.hpp"

#include <algorithm>
#include <utility>

#include "museum/book.hpp"
#include "museum/condition_report.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/library.hpp"
#include "museum/publication.hpp"
#include "museum/researcher.hpp"
#include "museum/restoration_lab.hpp"

namespace museum {

ResearchProject::ResearchProject(std::string title, std::string leadResearcherId, double budget)
    : title_(std::move(title)), leadResearcherId_(std::move(leadResearcherId)), budget_(budget) {
    if (title_.empty() || leadResearcherId_.empty()) {
        throw ResearchException("project title and lead researcher id must not be empty");
    }
    if (budget_ < 0.0) {
        throw ResearchException("project budget must not be negative");
    }
}

void ResearchProject::AddFinding(const std::string& finding) {
    if (completed_) {
        throw ResearchException("cannot add findings to a completed project");
    }
    if (finding.empty()) {
        throw ResearchException("finding must not be empty");
    }
    findings_.push_back(finding);
}

void ResearchProject::AddPublication(const Publication& publication) {
    if (completed_) {
        throw ResearchException("cannot add publications to a completed project");
    }
    publications_.push_back(publication);
}

void ResearchProject::Complete() {
    if (completed_) {
        throw ResearchException("project is already complete");
    }
    completed_ = true;
}

bool ResearchProject::LedBy(const Researcher& researcher) const {
    return leadResearcherId_ == researcher.Id();
}

}  // namespace museum
