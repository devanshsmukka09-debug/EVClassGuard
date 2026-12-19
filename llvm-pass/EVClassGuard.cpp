#include "llvm/IR/Module.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/IR/InstIterator.h"

using namespace llvm;

namespace {

class EVClassGuard : public PassInfoMixin<EVClassGuard> {

public:

    PreservedAnalyses run(Module &M,
                          ModuleAnalysisManager &) {

        errs() << "\n===== EVClassGuard Analysis =====\n";

        for (GlobalVariable &G : M.globals()) {
            StringRef N = G.getName();

            if (N.starts_with("_ZTV")) {
                errs() << "[OOP] Virtual table detected: "
                       << N << "\n";
            }
        }

        for (Function &F : M) {

            StringRef N = F.getName();

            if (F.isDeclaration())
                continue;

            errs() << "\n[FUNCTION] " << N << "\n";

            if (N.contains("Battery") ||
                N.contains("battery"))
                errs() << "[EV] Battery-related method\n";

            if (N.contains("Motor") ||
                N.contains("motor"))
                errs() << "[EV] Motor-related method\n";

            if (N.contains("charge") ||
                N.contains("Charge"))
                errs() << "[EV] Charging-related method\n";

            for (Instruction &I : instructions(F)) {

                auto *Call = dyn_cast<CallBase>(&I);

                if (!Call)
                    continue;

                Function *Callee = Call->getCalledFunction();

                if (!Callee)
                    continue;

                StringRef CN = Callee->getName();

                if (CN == "strcpy" || CN == "system")
                    errs() << "[WARNING] Review unsafe call: "
                           << CN << "\n";
            }
        }

        errs() << "\n===== Analysis Complete =====\n";

        return PreservedAnalyses::all();
    }
};

}

extern "C" LLVM_ATTRIBUTE_WEAK
PassPluginLibraryInfo llvmGetPassPluginInfo() {

    return {
        LLVM_PLUGIN_API_VERSION,
        "EVClassGuard",
        LLVM_VERSION_STRING,

        [](PassBuilder &PB) {
            PB.registerPipelineParsingCallback(
                [](StringRef Name,
                   ModulePassManager &MPM,
                   ArrayRef<PassBuilder::PipelineElement>) {

                    if (Name == "ev-class-guard") {
                        MPM.addPass(EVClassGuard());
                        return true;
                    }

                    return false;
                }
            );
        }
    };
}
