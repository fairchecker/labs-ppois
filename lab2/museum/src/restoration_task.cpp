#include "museum/restoration_task.hpp"

#include <algorithm>
#include <utility>

#include "museum/book.hpp"
#include "museum/condition_report.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/library.hpp"
#include "museum/publication.hpp"
#include "museum/research_project.hpp"
#include "museum/researcher.hpp"
#include "museum/restoration_lab.hpp"

namespace museum {

RestorationTask::RestorationTask(std::string id, std::string exhibitId, std::string restorerId,
                                 double hourlyRate)
    : id_(std::move(id)),
      exhibitId_(std::move(exhibitId)),
      restorerId_(std::move(restorerId)),
      status_("pending"),
      hourlyRate_(hourlyRate) {
    if (id_.empty() || exhibitId_.empty() || restorerId_.empty()) {
        throw RestorationException("restoration task ids must not be empty");
    }
    if (hourlyRate_ < 0.0) {
        throw RestorationException("restoration hourly rate must not be negative");
    }
}

void RestorationTask::Start() {
    if (status_ != "pending") {
        throw RestorationException("only pending tasks can be started");
    }
    status_ = "in progress";
}

void RestorationTask::AddHours(double hours) {
    if (status_ != "in progress") {
        throw RestorationException("hours can only be added to a task in progress");
    }
    if (hours <= 0.0) {
        throw RestorationException("restoration hours must be positive");
    }
    hoursSpent_ += hours;
}

void RestorationTask::Complete() {
    if (status_ != "in progress") {
        throw RestorationException("only tasks in progress can be completed");
    }
    status_ = "completed";
}

double RestorationTask::Cost() const { return hoursSpent_ * hourlyRate_; }

}  // namespace museum
