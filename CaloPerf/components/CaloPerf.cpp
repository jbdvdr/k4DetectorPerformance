/*
 * Copyright (c) 2020-2024 Key4hep-Project.
 *
 * This file is part of Key4hep.
 * See https://key4hep.github.io/key4hep-doc/ for further info.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include "Gaudi/Property.h"

#include "edm4hep/CalorimeterHitCollection.h"
#include "podio/UserDataCollection.h"

#include "k4FWCore/Transformer.h"

#include <string>

/**
 * Toto
 * 
 */

struct CaloPerf final
    : k4FWCore::MultiTransformer<std::tuple<podio::UserDataCollection<float>>(
          const edm4hep::CalorimeterHitCollection&)> {
  CaloPerf(const std::string& name, ISvcLocator* svcLoc)
      : MultiTransformer(
            name, svcLoc,
            {KeyValues("InputCells", {"ECalBarrelModuleThetaMergedPositioned"})},
            {KeyValues("OutputTotalCellEenergy", {"ECelltot"})}) {}

  std::tuple<podio::UserDataCollection<float>>
  operator()(const edm4hep::CalorimeterHitCollection& cells) const override {
    // create the collection we will return
    podio::UserDataCollection<float> ud_datacoll;
    float sumE = 0;
    for (const auto& cell : cells) {
      debug() << "cell " << cell.getCellID() << " E = " << cell.getEnergy() << endmsg;
      sumE += cell.getEnergy();
    }
    ud_datacoll.push_back(sumE);
    return std::make_tuple(std::move(ud_datacoll));
  }

private:
  /// Configurable property to decide whether to produce validation plots
  Gaudi::Property<bool> m_produceValidationDistributions{this, "ProduceValidationDistributions", true,
                                                         "Decide whether to produce validation distributions or not"};

};

DECLARE_COMPONENT(CaloPerf)
