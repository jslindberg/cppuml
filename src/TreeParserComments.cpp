// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Comment parsing functions
// Date:     20 August 2025
// Author:   J. S. Lindberg
//
// Copyright (C) 2026 Jon S. Lindberg
//
// This file is part of cppuml.
//
// cppuml is free software: you can redistribute it and/or modify it under the
// terms of the GNU Lesser General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
// details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
//
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "TreeParser.h"
#include "TreeParserComments.h"
#include "UMLConfig.h"
#include "UMLImplementations.h"
#include "UtilityFunctions.h"

#include <Classifier.h>
#include <Comment.h>
#include <Element.h>
#include <Substitution.h>

#include <llvm/Support/Debug.h>			// for LLVM_DEBUG

#include <clang/AST/Attr.h>			// for Attr, attr::Kind
#include <clang/AST/Decl.h>			// for Decl, TypedefNameDecl
#include <clang/Basic/SourceLocation.h>	// for FullSourceLoc, SourceLocation

#include <array>
#include <filesystem>
#include <map>
#include <string_view>
#include <utility>

#define DEBUG_TYPE "TreeParserComment"


static SourceSpanKey makeSourceSpanKey(const std::string & filename,
  unsigned startLineNumber,
  unsigned startColumnNumber,
  unsigned endLineNumber,
  unsigned endColumnNumber)
{
	return {
		filename,
		startLineNumber,
		startColumnNumber,
		endLineNumber,
		endColumnNumber
	};
}

struct AttributeKindSpec
{
	clang::attr::Kind	kind;
	std::string_view	name;
};

static const std::array<AttributeKindSpec, 401>	attributeKindSpecs =
{{
	{clang::attr::Kind::AddressSpace, "AddressSpace"},
	{clang::attr::Kind::Allocating, "Allocating"},
	{clang::attr::Kind::AnnotateType, "AnnotateType"},
	{clang::attr::Kind::ArmAgnostic, "ArmAgnostic"},
	{clang::attr::Kind::ArmIn, "ArmIn"},
	{clang::attr::Kind::ArmInOut, "ArmInOut"},
	{clang::attr::Kind::ArmMveStrictPolymorphism, "ArmMveStrictPolymorphism"},
	{clang::attr::Kind::ArmOut, "ArmOut"},
	{clang::attr::Kind::ArmPreserves, "ArmPreserves"},
	{clang::attr::Kind::ArmStreaming, "ArmStreaming"},
	{clang::attr::Kind::ArmStreamingCompatible, "ArmStreamingCompatible"},
	{clang::attr::Kind::BTFTypeTag, "BTFTypeTag"},
	{clang::attr::Kind::Blocking, "Blocking"},
	{clang::attr::Kind::CFIUncheckedCallee, "CFIUncheckedCallee"},
	{clang::attr::Kind::CmseNSCall, "CmseNSCall"},
	{clang::attr::Kind::ExtVectorType, "ExtVectorType"},
	{clang::attr::Kind::HLSLContainedType, "HLSLContainedType"},
	{clang::attr::Kind::HLSLGroupSharedAddressSpace, "HLSLGroupSharedAddressSpace"},
	{clang::attr::Kind::HLSLROV, "HLSLROV"},
	{clang::attr::Kind::HLSLRawBuffer, "HLSLRawBuffer"},
	{clang::attr::Kind::HLSLResourceClass, "HLSLResourceClass"},
	{clang::attr::Kind::NoDeref, "NoDeref"},
	{clang::attr::Kind::NonAllocating, "NonAllocating"},
	{clang::attr::Kind::NonBlocking, "NonBlocking"},
	{clang::attr::Kind::ObjCGC, "ObjCGC"},
	{clang::attr::Kind::ObjCInertUnsafeUnretained, "ObjCInertUnsafeUnretained"},
	{clang::attr::Kind::ObjCKindOf, "ObjCKindOf"},
	{clang::attr::Kind::OpenCLConstantAddressSpace, "OpenCLConstantAddressSpace"},
	{clang::attr::Kind::OpenCLGenericAddressSpace, "OpenCLGenericAddressSpace"},
	{clang::attr::Kind::OpenCLGlobalAddressSpace, "OpenCLGlobalAddressSpace"},
	{clang::attr::Kind::OpenCLGlobalDeviceAddressSpace, "OpenCLGlobalDeviceAddressSpace"},
	{clang::attr::Kind::OpenCLGlobalHostAddressSpace, "OpenCLGlobalHostAddressSpace"},
	{clang::attr::Kind::OpenCLLocalAddressSpace, "OpenCLLocalAddressSpace"},
	{clang::attr::Kind::OpenCLPrivateAddressSpace, "OpenCLPrivateAddressSpace"},
	{clang::attr::Kind::PointerAuth, "PointerAuth"},
	{clang::attr::Kind::Ptr32, "Ptr32"},
	{clang::attr::Kind::Ptr64, "Ptr64"},
	{clang::attr::Kind::SPtr, "SPtr"},
	{clang::attr::Kind::TypeNonNull, "TypeNonNull"},
	{clang::attr::Kind::TypeNullUnspecified, "TypeNullUnspecified"},
	{clang::attr::Kind::TypeNullableResult, "TypeNullableResult"},
	{clang::attr::Kind::UPtr, "UPtr"},
	{clang::attr::Kind::FallThrough, "FallThrough"},
	{clang::attr::Kind::Likely, "Likely"},
	{clang::attr::Kind::MustTail, "MustTail"},
	{clang::attr::Kind::OpenCLUnrollHint, "OpenCLUnrollHint"},
	{clang::attr::Kind::Suppress, "Suppress"},
	{clang::attr::Kind::Unlikely, "Unlikely"},
	{clang::attr::Kind::NoMerge, "NoMerge"},
	{clang::attr::Kind::AArch64VectorPcs, "AArch64VectorPcs"},
	{clang::attr::Kind::AcquireHandle, "AcquireHandle"},
	{clang::attr::Kind::AnyX86NoCfCheck, "AnyX86NoCfCheck"},
	{clang::attr::Kind::CDecl, "CDecl"},
	{clang::attr::Kind::CountedBy, "CountedBy"},
	{clang::attr::Kind::CountedByOrNull, "CountedByOrNull"},
	{clang::attr::Kind::DeviceKernel, "DeviceKernel"},
	{clang::attr::Kind::FastCall, "FastCall"},
	{clang::attr::Kind::IntelOclBicc, "IntelOclBicc"},
	{clang::attr::Kind::LifetimeBound, "LifetimeBound"},
	{clang::attr::Kind::LifetimeCaptureBy, "LifetimeCaptureBy"},
	{clang::attr::Kind::MSABI, "MSABI"},
	{clang::attr::Kind::NSReturnsRetained, "NSReturnsRetained"},
	{clang::attr::Kind::ObjCOwnership, "ObjCOwnership"},
	{clang::attr::Kind::Pascal, "Pascal"},
	{clang::attr::Kind::Pcs, "Pcs"},
	{clang::attr::Kind::PreserveAll, "PreserveAll"},
	{clang::attr::Kind::PreserveMost, "PreserveMost"},
	{clang::attr::Kind::PreserveNone, "PreserveNone"},
	{clang::attr::Kind::RISCVVLSCC, "RISCVVLSCC"},
	{clang::attr::Kind::RISCVVectorCC, "RISCVVectorCC"},
	{clang::attr::Kind::RegCall, "RegCall"},
	{clang::attr::Kind::SizedBy, "SizedBy"},
	{clang::attr::Kind::SizedByOrNull, "SizedByOrNull"},
	{clang::attr::Kind::StdCall, "StdCall"},
	{clang::attr::Kind::SwiftAsyncCall, "SwiftAsyncCall"},
	{clang::attr::Kind::SwiftCall, "SwiftCall"},
	{clang::attr::Kind::SysVABI, "SysVABI"},
	{clang::attr::Kind::ThisCall, "ThisCall"},
	{clang::attr::Kind::TypeNullable, "TypeNullable"},
	{clang::attr::Kind::VectorCall, "VectorCall"},
	{clang::attr::Kind::HLSLParamModifier, "HLSLParamModifier"},
	{clang::attr::Kind::SwiftAsyncContext, "SwiftAsyncContext"},
	{clang::attr::Kind::SwiftContext, "SwiftContext"},
	{clang::attr::Kind::SwiftErrorResult, "SwiftErrorResult"},
	{clang::attr::Kind::SwiftIndirectResult, "SwiftIndirectResult"},
	{clang::attr::Kind::Annotate, "Annotate"},
	{clang::attr::Kind::CFConsumed, "CFConsumed"},
	{clang::attr::Kind::CarriesDependency, "CarriesDependency"},
	{clang::attr::Kind::NSConsumed, "NSConsumed"},
	{clang::attr::Kind::NonNull, "NonNull"},
	{clang::attr::Kind::OSConsumed, "OSConsumed"},
	{clang::attr::Kind::PassObjectSize, "PassObjectSize"},
	{clang::attr::Kind::ReleaseHandle, "ReleaseHandle"},
	{clang::attr::Kind::UseHandle, "UseHandle"},
	{clang::attr::Kind::AMDGPUMaxNumWorkGroups, "AMDGPUMaxNumWorkGroups"},
	{clang::attr::Kind::AMDGPUFlatWorkGroupSize, "AMDGPUFlatWorkGroupSize"},
	{clang::attr::Kind::AMDGPUNumSGPR, "AMDGPUNumSGPR"},
	{clang::attr::Kind::AMDGPUNumVGPR, "AMDGPUNumVGPR"},
	{clang::attr::Kind::AMDGPUWavesPerEU, "AMDGPUWavesPerEU"},
	{clang::attr::Kind::ARMInterrupt, "ARMInterrupt"},
	{clang::attr::Kind::ARMInterruptSaveFP, "ARMInterruptSaveFP"},
	{clang::attr::Kind::ARMSaveFP, "ARMSaveFP"},
	{clang::attr::Kind::AVRInterrupt, "AVRInterrupt"},
	{clang::attr::Kind::AVRSignal, "AVRSignal"},
	{clang::attr::Kind::AcquireCapability, "AcquireCapability"},
	{clang::attr::Kind::AcquiredAfter, "AcquiredAfter"},
	{clang::attr::Kind::AcquiredBefore, "AcquiredBefore"},
	{clang::attr::Kind::AlignMac68k, "AlignMac68k"},
	{clang::attr::Kind::AlignNatural, "AlignNatural"},
	{clang::attr::Kind::Aligned, "Aligned"},
	{clang::attr::Kind::AllocAlign, "AllocAlign"},
	{clang::attr::Kind::AllocSize, "AllocSize"},
	{clang::attr::Kind::AlwaysDestroy, "AlwaysDestroy"},
	{clang::attr::Kind::AlwaysInline, "AlwaysInline"},
	{clang::attr::Kind::AnalyzerNoReturn, "AnalyzerNoReturn"},
	{clang::attr::Kind::AnyX86Interrupt, "AnyX86Interrupt"},
	{clang::attr::Kind::AnyX86NoCallerSavedRegisters, "AnyX86NoCallerSavedRegisters"},
	{clang::attr::Kind::ArcWeakrefUnavailable, "ArcWeakrefUnavailable"},
	{clang::attr::Kind::ArgumentWithTypeTag, "ArgumentWithTypeTag"},
	{clang::attr::Kind::ArmBuiltinAlias, "ArmBuiltinAlias"},
	{clang::attr::Kind::Artificial, "Artificial"},
	{clang::attr::Kind::AsmLabel, "AsmLabel"},
	{clang::attr::Kind::AssertCapability, "AssertCapability"},
	{clang::attr::Kind::AssumeAligned, "AssumeAligned"},
	{clang::attr::Kind::Availability, "Availability"},
	{clang::attr::Kind::BPFFastCall, "BPFFastCall"},
	{clang::attr::Kind::BPFPreserveAccessIndex, "BPFPreserveAccessIndex"},
	{clang::attr::Kind::BTFDeclTag, "BTFDeclTag"},
	{clang::attr::Kind::Blocks, "Blocks"},
	{clang::attr::Kind::Builtin, "Builtin"},
	{clang::attr::Kind::C11NoReturn, "C11NoReturn"},
	{clang::attr::Kind::CFAuditedTransfer, "CFAuditedTransfer"},
	{clang::attr::Kind::CFGuard, "CFGuard"},
	{clang::attr::Kind::CFICanonicalJumpTable, "CFICanonicalJumpTable"},
	{clang::attr::Kind::CFReturnsNotRetained, "CFReturnsNotRetained"},
	{clang::attr::Kind::CFReturnsRetained, "CFReturnsRetained"},
	{clang::attr::Kind::CFUnknownTransfer, "CFUnknownTransfer"},
	{clang::attr::Kind::CPUDispatch, "CPUDispatch"},
	{clang::attr::Kind::CPUSpecific, "CPUSpecific"},
	{clang::attr::Kind::CUDAConstant, "CUDAConstant"},
	{clang::attr::Kind::CUDADevice, "CUDADevice"},
	{clang::attr::Kind::CUDADeviceBuiltinSurfaceType, "CUDADeviceBuiltinSurfaceType"},
	{clang::attr::Kind::CUDADeviceBuiltinTextureType, "CUDADeviceBuiltinTextureType"},
	{clang::attr::Kind::CUDAGridConstant, "CUDAGridConstant"},
	{clang::attr::Kind::CUDAGlobal, "CUDAGlobal"},
	{clang::attr::Kind::CUDAHost, "CUDAHost"},
	{clang::attr::Kind::CUDAInvalidTarget, "CUDAInvalidTarget"},
	{clang::attr::Kind::CUDALaunchBounds, "CUDALaunchBounds"},
	{clang::attr::Kind::CUDAShared, "CUDAShared"},
	{clang::attr::Kind::CXX11NoReturn, "CXX11NoReturn"},
	{clang::attr::Kind::CallableWhen, "CallableWhen"},
	{clang::attr::Kind::Callback, "Callback"},
	{clang::attr::Kind::Capability, "Capability"},
	{clang::attr::Kind::CapturedRecord, "CapturedRecord"},
	{clang::attr::Kind::Cleanup, "Cleanup"},
	{clang::attr::Kind::ClspvLibclcBuiltin, "ClspvLibclcBuiltin"},
	{clang::attr::Kind::CmseNSEntry, "CmseNSEntry"},
	{clang::attr::Kind::CodeSeg, "CodeSeg"},
	{clang::attr::Kind::Cold, "Cold"},
	{clang::attr::Kind::Common, "Common"},
	{clang::attr::Kind::Const, "Const"},
	{clang::attr::Kind::ConstInit, "ConstInit"},
	{clang::attr::Kind::Constructor, "Constructor"},
	{clang::attr::Kind::Consumable, "Consumable"},
	{clang::attr::Kind::ConsumableAutoCast, "ConsumableAutoCast"},
	{clang::attr::Kind::ConsumableSetOnRead, "ConsumableSetOnRead"},
	{clang::attr::Kind::Convergent, "Convergent"},
	{clang::attr::Kind::CoroAwaitElidable, "CoroAwaitElidable"},
	{clang::attr::Kind::CoroAwaitElidableArgument, "CoroAwaitElidableArgument"},
	{clang::attr::Kind::DLLExport, "DLLExport"},
	{clang::attr::Kind::DLLExportStaticLocal, "DLLExportStaticLocal"},
	{clang::attr::Kind::DLLImport, "DLLImport"},
	{clang::attr::Kind::DLLImportStaticLocal, "DLLImportStaticLocal"},
	{clang::attr::Kind::Deprecated, "Deprecated"},
	{clang::attr::Kind::Destructor, "Destructor"},
	{clang::attr::Kind::DiagnoseAsBuiltin, "DiagnoseAsBuiltin"},
	{clang::attr::Kind::DiagnoseIf, "DiagnoseIf"},
	{clang::attr::Kind::DisableSanitizerInstrumentation, "DisableSanitizerInstrumentation"},
	{clang::attr::Kind::DisableTailCalls, "DisableTailCalls"},
	{clang::attr::Kind::EmptyBases, "EmptyBases"},
	{clang::attr::Kind::EnableIf, "EnableIf"},
	{clang::attr::Kind::EnforceTCB, "EnforceTCB"},
	{clang::attr::Kind::EnforceTCBLeaf, "EnforceTCBLeaf"},
	{clang::attr::Kind::EnumExtensibility, "EnumExtensibility"},
	{clang::attr::Kind::Error, "Error"},
	{clang::attr::Kind::ExcludeFromExplicitInstantiation, "ExcludeFromExplicitInstantiation"},
	{clang::attr::Kind::ExplicitInit, "ExplicitInit"},
	{clang::attr::Kind::ExternalSourceSymbol, "ExternalSourceSymbol"},
	{clang::attr::Kind::Final, "Final"},
	{clang::attr::Kind::FlagEnum, "FlagEnum"},
	{clang::attr::Kind::Flatten, "Flatten"},
	{clang::attr::Kind::Format, "Format"},
	{clang::attr::Kind::FormatMatches, "FormatMatches"},
	{clang::attr::Kind::FormatArg, "FormatArg"},
	{clang::attr::Kind::GNUInline, "GNUInline"},
	{clang::attr::Kind::GuardedBy, "GuardedBy"},
	{clang::attr::Kind::GuardedVar, "GuardedVar"},
	{clang::attr::Kind::HIPManaged, "HIPManaged"},
	{clang::attr::Kind::Hot, "Hot"},
	{clang::attr::Kind::IBAction, "IBAction"},
	{clang::attr::Kind::IBOutlet, "IBOutlet"},
	{clang::attr::Kind::IBOutletCollection, "IBOutletCollection"},
	{clang::attr::Kind::InferredNoReturn, "InferredNoReturn"},
	{clang::attr::Kind::InitPriority, "InitPriority"},
	{clang::attr::Kind::InternalLinkage, "InternalLinkage"},
	{clang::attr::Kind::LTOVisibilityPublic, "LTOVisibilityPublic"},
	{clang::attr::Kind::LayoutVersion, "LayoutVersion"},
	{clang::attr::Kind::Leaf, "Leaf"},
	{clang::attr::Kind::LockReturned, "LockReturned"},
	{clang::attr::Kind::LocksExcluded, "LocksExcluded"},
	{clang::attr::Kind::M68kInterrupt, "M68kInterrupt"},
	{clang::attr::Kind::MIGServerRoutine, "MIGServerRoutine"},
	{clang::attr::Kind::MSAllocator, "MSAllocator"},
	{clang::attr::Kind::MSInheritance, "MSInheritance"},
	{clang::attr::Kind::MSNoVTable, "MSNoVTable"},
	{clang::attr::Kind::MSP430Interrupt, "MSP430Interrupt"},
	{clang::attr::Kind::MSStruct, "MSStruct"},
	{clang::attr::Kind::MSVtorDisp, "MSVtorDisp"},
	{clang::attr::Kind::MaxFieldAlignment, "MaxFieldAlignment"},
	{clang::attr::Kind::MayAlias, "MayAlias"},
	{clang::attr::Kind::MicroMips, "MicroMips"},
	{clang::attr::Kind::MinSize, "MinSize"},
	{clang::attr::Kind::MinVectorWidth, "MinVectorWidth"},
	{clang::attr::Kind::Mips16, "Mips16"},
	{clang::attr::Kind::MipsInterrupt, "MipsInterrupt"},
	{clang::attr::Kind::MipsLongCall, "MipsLongCall"},
	{clang::attr::Kind::MipsShortCall, "MipsShortCall"},
	{clang::attr::Kind::NSConsumesSelf, "NSConsumesSelf"},
	{clang::attr::Kind::NSErrorDomain, "NSErrorDomain"},
	{clang::attr::Kind::NSReturnsAutoreleased, "NSReturnsAutoreleased"},
	{clang::attr::Kind::NSReturnsNotRetained, "NSReturnsNotRetained"},
	{clang::attr::Kind::Naked, "Naked"},
	{clang::attr::Kind::NoAlias, "NoAlias"},
	{clang::attr::Kind::NoCommon, "NoCommon"},
	{clang::attr::Kind::NoConvergent, "NoConvergent"},
	{clang::attr::Kind::NoDebug, "NoDebug"},
	{clang::attr::Kind::NoDestroy, "NoDestroy"},
	{clang::attr::Kind::NoDuplicate, "NoDuplicate"},
	{clang::attr::Kind::NoInline, "NoInline"},
	{clang::attr::Kind::NoInstrumentFunction, "NoInstrumentFunction"},
	{clang::attr::Kind::NoMicroMips, "NoMicroMips"},
	{clang::attr::Kind::NoMips16, "NoMips16"},
	{clang::attr::Kind::NoProfileFunction, "NoProfileFunction"},
	{clang::attr::Kind::NoReturn, "NoReturn"},
	{clang::attr::Kind::NoSanitize, "NoSanitize"},
	{clang::attr::Kind::NoSpecializations, "NoSpecializations"},
	{clang::attr::Kind::NoSpeculativeLoadHardening, "NoSpeculativeLoadHardening"},
	{clang::attr::Kind::NoSplitStack, "NoSplitStack"},
	{clang::attr::Kind::NoStackProtector, "NoStackProtector"},
	{clang::attr::Kind::NoThreadSafetyAnalysis, "NoThreadSafetyAnalysis"},
	{clang::attr::Kind::NoThrow, "NoThrow"},
	{clang::attr::Kind::NoTrivialAutoVarInit, "NoTrivialAutoVarInit"},
	{clang::attr::Kind::NoUniqueAddress, "NoUniqueAddress"},
	{clang::attr::Kind::NoUwtable, "NoUwtable"},
	{clang::attr::Kind::NonString, "NonString"},
	{clang::attr::Kind::NotTailCalled, "NotTailCalled"},
	{clang::attr::Kind::OMPAllocateDecl, "OMPAllocateDecl"},
	{clang::attr::Kind::OMPAssume, "OMPAssume"},
	{clang::attr::Kind::OMPCaptureNoInit, "OMPCaptureNoInit"},
	{clang::attr::Kind::OMPDeclareTargetDecl, "OMPDeclareTargetDecl"},
	{clang::attr::Kind::OMPDeclareVariant, "OMPDeclareVariant"},
	{clang::attr::Kind::OMPThreadPrivateDecl, "OMPThreadPrivateDecl"},
	{clang::attr::Kind::OSConsumesThis, "OSConsumesThis"},
	{clang::attr::Kind::OSReturnsNotRetained, "OSReturnsNotRetained"},
	{clang::attr::Kind::OSReturnsRetained, "OSReturnsRetained"},
	{clang::attr::Kind::OSReturnsRetainedOnNonZero, "OSReturnsRetainedOnNonZero"},
	{clang::attr::Kind::OSReturnsRetainedOnZero, "OSReturnsRetainedOnZero"},
	{clang::attr::Kind::ObjCBridge, "ObjCBridge"},
	{clang::attr::Kind::ObjCBridgeMutable, "ObjCBridgeMutable"},
	{clang::attr::Kind::ObjCBridgeRelated, "ObjCBridgeRelated"},
	{clang::attr::Kind::ObjCException, "ObjCException"},
	{clang::attr::Kind::ObjCExplicitProtocolImpl, "ObjCExplicitProtocolImpl"},
	{clang::attr::Kind::ObjCExternallyRetained, "ObjCExternallyRetained"},
	{clang::attr::Kind::ObjCIndependentClass, "ObjCIndependentClass"},
	{clang::attr::Kind::ObjCMethodFamily, "ObjCMethodFamily"},
	{clang::attr::Kind::ObjCNSObject, "ObjCNSObject"},
	{clang::attr::Kind::ObjCPreciseLifetime, "ObjCPreciseLifetime"},
	{clang::attr::Kind::ObjCRequiresPropertyDefs, "ObjCRequiresPropertyDefs"},
	{clang::attr::Kind::ObjCRequiresSuper, "ObjCRequiresSuper"},
	{clang::attr::Kind::ObjCReturnsInnerPointer, "ObjCReturnsInnerPointer"},
	{clang::attr::Kind::ObjCRootClass, "ObjCRootClass"},
	{clang::attr::Kind::ObjCSubclassingRestricted, "ObjCSubclassingRestricted"},
	{clang::attr::Kind::OpenACCRoutineAnnot, "OpenACCRoutineAnnot"},
	{clang::attr::Kind::OpenACCRoutineDecl, "OpenACCRoutineDecl"},
	{clang::attr::Kind::OpenCLIntelReqdSubGroupSize, "OpenCLIntelReqdSubGroupSize"},
	{clang::attr::Kind::OptimizeNone, "OptimizeNone"},
	{clang::attr::Kind::Override, "Override"},
	{clang::attr::Kind::Owner, "Owner"},
	{clang::attr::Kind::Ownership, "Ownership"},
	{clang::attr::Kind::Packed, "Packed"},
	{clang::attr::Kind::ParamTypestate, "ParamTypestate"},
	{clang::attr::Kind::PatchableFunctionEntry, "PatchableFunctionEntry"},
	{clang::attr::Kind::Pointer, "Pointer"},
	{clang::attr::Kind::PragmaClangBSSSection, "PragmaClangBSSSection"},
	{clang::attr::Kind::PragmaClangDataSection, "PragmaClangDataSection"},
	{clang::attr::Kind::PragmaClangRelroSection, "PragmaClangRelroSection"},
	{clang::attr::Kind::PragmaClangRodataSection, "PragmaClangRodataSection"},
	{clang::attr::Kind::PragmaClangTextSection, "PragmaClangTextSection"},
	{clang::attr::Kind::PreferredName, "PreferredName"},
	{clang::attr::Kind::PtGuardedBy, "PtGuardedBy"},
	{clang::attr::Kind::PtGuardedVar, "PtGuardedVar"},
	{clang::attr::Kind::Pure, "Pure"},
	{clang::attr::Kind::RISCVInterrupt, "RISCVInterrupt"},
	{clang::attr::Kind::RandomizeLayout, "RandomizeLayout"},
	{clang::attr::Kind::ReadOnlyPlacement, "ReadOnlyPlacement"},
	{clang::attr::Kind::ReentrantCapability, "ReentrantCapability"},
	{clang::attr::Kind::Reinitializes, "Reinitializes"},
	{clang::attr::Kind::ReleaseCapability, "ReleaseCapability"},
	{clang::attr::Kind::Replaceable, "Replaceable"},
	{clang::attr::Kind::ReqdWorkGroupSize, "ReqdWorkGroupSize"},
	{clang::attr::Kind::RequiresCapability, "RequiresCapability"},
	{clang::attr::Kind::Restrict, "Restrict"},
	{clang::attr::Kind::Retain, "Retain"},
	{clang::attr::Kind::ReturnTypestate, "ReturnTypestate"},
	{clang::attr::Kind::ReturnsNonNull, "ReturnsNonNull"},
	{clang::attr::Kind::ReturnsTwice, "ReturnsTwice"},
	{clang::attr::Kind::SYCLKernelEntryPoint, "SYCLKernelEntryPoint"},
	{clang::attr::Kind::SYCLSpecialClass, "SYCLSpecialClass"},
	{clang::attr::Kind::ScopedLockable, "ScopedLockable"},
	{clang::attr::Kind::Section, "Section"},
	{clang::attr::Kind::SelectAny, "SelectAny"},
	{clang::attr::Kind::Sentinel, "Sentinel"},
	{clang::attr::Kind::SetTypestate, "SetTypestate"},
	{clang::attr::Kind::SpeculativeLoadHardening, "SpeculativeLoadHardening"},
	{clang::attr::Kind::StandaloneDebug, "StandaloneDebug"},
	{clang::attr::Kind::StrictFP, "StrictFP"},
	{clang::attr::Kind::SwiftAsync, "SwiftAsync"},
	{clang::attr::Kind::SwiftAsyncError, "SwiftAsyncError"},
	{clang::attr::Kind::SwiftAsyncName, "SwiftAsyncName"},
	{clang::attr::Kind::SwiftAttr, "SwiftAttr"},
	{clang::attr::Kind::SwiftBridge, "SwiftBridge"},
	{clang::attr::Kind::SwiftBridgedTypedef, "SwiftBridgedTypedef"},
	{clang::attr::Kind::SwiftError, "SwiftError"},
	{clang::attr::Kind::SwiftName, "SwiftName"},
	{clang::attr::Kind::SwiftNewType, "SwiftNewType"},
	{clang::attr::Kind::SwiftPrivate, "SwiftPrivate"},
	{clang::attr::Kind::TLSModel, "TLSModel"},
	{clang::attr::Kind::Target, "Target"},
	{clang::attr::Kind::TargetClones, "TargetClones"},
	{clang::attr::Kind::TestTypestate, "TestTypestate"},
	{clang::attr::Kind::TransparentUnion, "TransparentUnion"},
	{clang::attr::Kind::TrivialABI, "TrivialABI"},
	{clang::attr::Kind::TriviallyRelocatable, "TriviallyRelocatable"},
	{clang::attr::Kind::TryAcquireCapability, "TryAcquireCapability"},
	{clang::attr::Kind::TypeTagForDatatype, "TypeTagForDatatype"},
	{clang::attr::Kind::TypeVisibility, "TypeVisibility"},
	{clang::attr::Kind::Unavailable, "Unavailable"},
	{clang::attr::Kind::Uninitialized, "Uninitialized"},
	{clang::attr::Kind::Unused, "Unused"},
	{clang::attr::Kind::Used, "Used"},
	{clang::attr::Kind::UsingIfExists, "UsingIfExists"},
	{clang::attr::Kind::Uuid, "Uuid"},
	{clang::attr::Kind::VTablePointerAuthentication, "VTablePointerAuthentication"},
	{clang::attr::Kind::VecReturn, "VecReturn"},
	{clang::attr::Kind::VecTypeHint, "VecTypeHint"},
	{clang::attr::Kind::Visibility, "Visibility"},
	{clang::attr::Kind::WarnUnused, "WarnUnused"},
	{clang::attr::Kind::WarnUnusedResult, "WarnUnusedResult"},
	{clang::attr::Kind::Weak, "Weak"},
	{clang::attr::Kind::WeakImport, "WeakImport"},
	{clang::attr::Kind::WeakRef, "WeakRef"},
	{clang::attr::Kind::WebAssemblyExportName, "WebAssemblyExportName"},
	{clang::attr::Kind::WebAssemblyImportModule, "WebAssemblyImportModule"},
	{clang::attr::Kind::WebAssemblyImportName, "WebAssemblyImportName"},
	{clang::attr::Kind::WorkGroupSizeHint, "WorkGroupSizeHint"},
	{clang::attr::Kind::X86ForceAlignArgPointer, "X86ForceAlignArgPointer"},
	{clang::attr::Kind::XRayInstrument, "XRayInstrument"},
	{clang::attr::Kind::XRayLogArgs, "XRayLogArgs"},
	{clang::attr::Kind::AbiTag, "AbiTag"},
	{clang::attr::Kind::Alias, "Alias"},
	{clang::attr::Kind::AlignValue, "AlignValue"},
	{clang::attr::Kind::BuiltinAlias, "BuiltinAlias"},
	{clang::attr::Kind::CalledOnce, "CalledOnce"},
	{clang::attr::Kind::IFunc, "IFunc"},
	{clang::attr::Kind::InitSeg, "InitSeg"},
	{clang::attr::Kind::LoaderUninitialized, "LoaderUninitialized"},
	{clang::attr::Kind::LoopHint, "LoopHint"},
	{clang::attr::Kind::Mode, "Mode"},
	{clang::attr::Kind::NoBuiltin, "NoBuiltin"},
	{clang::attr::Kind::NoEscape, "NoEscape"},
	{clang::attr::Kind::OMPCaptureKind, "OMPCaptureKind"},
	{clang::attr::Kind::OMPDeclareSimdDecl, "OMPDeclareSimdDecl"},
	{clang::attr::Kind::OMPReferencedVar, "OMPReferencedVar"},
	{clang::attr::Kind::ObjCBoxable, "ObjCBoxable"},
	{clang::attr::Kind::ObjCClassStub, "ObjCClassStub"},
	{clang::attr::Kind::ObjCDesignatedInitializer, "ObjCDesignatedInitializer"},
	{clang::attr::Kind::ObjCDirect, "ObjCDirect"},
	{clang::attr::Kind::ObjCDirectMembers, "ObjCDirectMembers"},
	{clang::attr::Kind::ObjCNonLazyClass, "ObjCNonLazyClass"},
	{clang::attr::Kind::ObjCNonRuntimeProtocol, "ObjCNonRuntimeProtocol"},
	{clang::attr::Kind::ObjCRuntimeName, "ObjCRuntimeName"},
	{clang::attr::Kind::ObjCRuntimeVisible, "ObjCRuntimeVisible"},
	{clang::attr::Kind::OpenCLAccess, "OpenCLAccess"},
	{clang::attr::Kind::Overloadable, "Overloadable"},
	{clang::attr::Kind::RootSignature, "RootSignature"},
	{clang::attr::Kind::SwiftNullability, "SwiftNullability"},
	{clang::attr::Kind::SwiftObjCMembers, "SwiftObjCMembers"},
	{clang::attr::Kind::SwiftType, "SwiftType"},
	{clang::attr::Kind::SwiftVersionedAddition, "SwiftVersionedAddition"},
	{clang::attr::Kind::SwiftVersionedRemoval, "SwiftVersionedRemoval"},
	{clang::attr::Kind::Thread, "Thread"},
}};

static std::string_view getAttributeKindString(clang::attr::Kind kind)
{
	for (const AttributeKindSpec & spec : attributeKindSpecs)
		if (spec.kind == kind)
			return spec.name;

	return "Unknown attribute";
}

namespace TreeParserComments
{
	static void	mergeTypedefComment(std::shared_ptr<UML::Classification::Classifier> c,
	  const std::string & tdString,
	  bool isDirect);

static std::string formatLocation(const UMLConfig & config, const clang::FullSourceLoc & fullLocation)
{
	std::string	filepath;

	if (fullLocation.getFileEntryRef())
	{
		if (config.isCanonicalLocations())
		{
			try
			{
				filepath = std::filesystem::canonical(fullLocation.getFileEntryRef()->getName().str()).string();
			}
			catch (const std::filesystem::filesystem_error & e)
			{
				filepath = fullLocation.getFileEntryRef()->getName().str();
				LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ << ": unable to canonicalize " << filepath <<
				  " (" << e.what() << ")";});
			}
		}
		else if (config.isFileOnlyLocations())
			filepath = std::filesystem::path(fullLocation.getFileEntryRef()->getName().str()).filename().string();
		else
			filepath = fullLocation.getFileEntryRef()->getName().str();
	}
	else
		filepath	= "<unspecified>";

	if (!config.isOmitLocationLine())
		filepath += ":" + std::to_string(fullLocation.getSpellingLineNumber()) +
		  ":" + std::to_string(fullLocation.getSpellingColumnNumber());

	return filepath;
}

std::string locationCommentText(const UMLConfig & config, const clang::FullSourceLoc & fullLocation)
{
	return COMMENT_START + "\n  " + formatLocation(config, fullLocation);
}

bool appendLocationCommentOnce(const UMLConfig & config, std::shared_ptr<UML::CommonStructure::Element> element,
  const clang::FullSourceLoc & fullLocation, const std::string & label)
{
	std::shared_ptr<UML::CommonStructure::Comment>	locationComment(getLocationComment(element));
	const std::string				location(formatLocation(config, fullLocation));

#if (0)
//
// Something like this _should_ just block non-complete definitions from being included in the locations, but
// it causes unlikely side-effects in the type definitions perhaps related to the way that the return value is
// used by VisitCXXRecordDecl.
//
	if (config.isFullDefinitionLocation() && label.empty()) // i.e., if only including full definition and this is not...
		return !locationComment; // i.e., return true if we have not previously encountered this element's definition.
#endif

	if (locationComment)
	{
		if (locationComment->getBody().contains(location))
			return false;

		locationComment->setBody(locationComment->getBody() + "\n  " + location + label);
	}
	else
	{
		locationComment = std::make_shared<UML::CommonStructure::Comment>();
		locationComment->setBody(COMMENT_START + "\n  " + location + (config.isOmitLocationLine() ? "" : label));
		element->addOwnedComment(locationComment);
		locationComment->addAnnotatedElement(element);
	}

	return true;	// Comment added, i.e., the first time we've passed this location.
}

std::shared_ptr<UML::CommonStructure::Comment> getLocationComment(const std::shared_ptr<const UML::CommonStructure::Element> element)
{
	for (const std::shared_ptr<UML::CommonStructure::Comment> c : element->getOwnedComment())
		if (c->getBody().starts_with(COMMENT_START))
			return c;

	return std::shared_ptr<UML::CommonStructure::Comment>();
}

std::shared_ptr<UML::CommonStructure::Comment> getTypedefComment(const std::shared_ptr<UML::CommonStructure::Element> element)
{
	for (const std::shared_ptr<UML::CommonStructure::Comment> c : element->getOwnedComment())
		if (c->getBody().starts_with(TYPEDEF_COMMENT_START))
			return c;

	return std::shared_ptr<UML::CommonStructure::Comment>();
}

void mergeTypedefComment(std::shared_ptr<ClassRecord> typedefRecord,
  clang::TypedefNameDecl * declaration,
  const TreeParserVisitor * treeParser)
{
	const UMLConfig & config = treeParser->config();
	std::stringstream		tdEntry;
	std::shared_ptr<ClassImpl>	c(typedefRecord->node);

	tdEntry << typedefRecord->fullyQualifiedName;

	const clang::FullSourceLoc &	fullLocation(treeParser->getContext()->getFullLoc(declaration->getBeginLoc()));
	std::string			filepath;

	if (fullLocation.getFileEntryRef())
	{
		if (config.isCanonicalLocations())
		{
			try
			{
				filepath = std::filesystem::canonical(fullLocation.getFileEntryRef()->getName().str()).string();
			}
			catch (const std::filesystem::filesystem_error & e)
			{
				filepath = fullLocation.getFileEntryRef()->getName().str();
				LLVM_DEBUG({llvm::dbgs() << __FUNCTION__ << ": unable to canonicalize " << filepath <<
				  " (" << e.what() << ")";});
			}
		}
		else if (config.isFileOnlyLocations())
			filepath = std::filesystem::path(fullLocation.getFileEntryRef()->getName().str()).filename().string();
		else
			filepath = fullLocation.getFileEntryRef()->getName().str();
	}

	if (config.isOmitLocationLine())
	{
		if (!filepath.empty())
			tdEntry << " - " << filepath;
	}
	else
	{
		if (filepath.empty())
			tdEntry << " - " <<
			  fullLocation.getSpellingLineNumber() << ":" << fullLocation.getSpellingColumnNumber();
		else
			tdEntry << " - " <<
			  filepath << ":" << fullLocation.getSpellingLineNumber() << ":" << fullLocation.getSpellingColumnNumber();
	}

	mergeTypedefComment(c, tdEntry.str(), true);
}

void mergeTypedefComment(std::shared_ptr<UML::Classification::Classifier> c, const std::string & tdString, bool isDirect)
{
	if (c->getSubstitution().empty())
		return;

	for (std::shared_ptr<UML::Classification::Substitution> substitution = c->getSubstitution()[0];
	  substitution;
	  substitution = substitution->getContract()->getSubstitution().empty() ?
	    std::shared_ptr<UML::Classification::Substitution>() : substitution->getContract()->getSubstitution()[0])
	{
		std::shared_ptr<UML::Classification::Classifier>
		  contract(std::dynamic_pointer_cast<UML::Classification::Classifier>(substitution->getContract()));
		std::shared_ptr<UML::CommonStructure::Comment>	typedefComment(getTypedefComment(c));

		if (!typedefComment)
		{
			typedefComment	= std::make_shared<UML::CommonStructure::Comment>();
			contract->addOwnedComment(typedefComment);
			typedefComment->setBody(TYPEDEF_COMMENT_START + "\n" + tdString + (isDirect ? "" : " (indirect)"));
		}
		else if (!typedefComment->getBody().contains(tdString))
			typedefComment->setBody(typedefComment->getBody() + "\n" + tdString + (isDirect ? "" : " (indirect)"));

		mergeTypedefComment(contract, tdString, false);
	}
}

void recordComment(UMLConfig & config, const std::string & filename,
  unsigned startLineNumber,
  unsigned startColumnNumber,
  unsigned endLineNumber,
  unsigned endColumnNumber,
  const std::string & comment)
{
	auto & comments = config.analysisContext()->comments;
	auto & rawComments = config.analysisContext()->rawComments;

	std::istringstream	lines(comment);
	std::stringstream	cleanComment;
	bool			firstLine(true);

	for (std::string line; std::getline(lines, line); )
	{
		std::string::size_type	flagPos(line.find(config.getCommentFlag()));

		if (flagPos == std::string::npos)
		{
			cleanComment << (firstLine ? "" : "\n") << line;
			firstLine	= false;
		}
		else
		{
			std::string	elidedLine(line.substr(0, flagPos));

			if (elidedLine.find_first_not_of(" \t/*") != std::string::npos)
			{
				cleanComment << (firstLine ? "" : "\n") << elidedLine;
				firstLine	= false;
			}
		}
	}

	const SourceSpanKey span(makeSourceSpanKey(filename,
	  startLineNumber,
	  startColumnNumber,
	  endLineNumber,
	  endColumnNumber));

	rawComments[span] = comment;

	if (!config.getElisionFlag() && !cleanComment.str().empty())
		comments[span] = cleanComment.str();
}

void addHeaderComment(UMLConfig & config, std::shared_ptr<UML::CommonStructure::Element> element, const clang::FullSourceLoc & fullLocation)
{
	auto & comments = config.analysisContext()->comments;
	auto & rawComments = config.analysisContext()->rawComments;
	std::string		filename(fullLocation.getFileEntryRef() ?
				  fullLocation.getFileEntryRef()->getName().str() :
				  "<unspecified>");
	unsigned		lineNumber(fullLocation.getSpellingLineNumber());
	std::stringstream	headerComment;
	std::stringstream	rawHeaderComment;
	bool			firstComment(true);

	//
	// The 'comments' map stores entries as:
	//   pair<SourceSpanKey, commentText>
	// The SourceSpanKey identifies the full source span of a raw comment, and the string value is the
	// cleaned text recorded from that span.  Here we look for comments in the same file whose
	// ending line is adjacent to the declaration line so they can be attached as header comments.
	//
	for (const std::pair<SourceSpanKey, std::string> & comment : rawComments)
		if (comment.first.filename == filename &&
		  (comment.first.endLineNumber == lineNumber ||
		    (comment.first.endLineNumber < lineNumber &&
		      (comment.first.endLineNumber + 1) == lineNumber)))
			{
				const std::string separator(firstComment ? "" : "\n---- Next Comment ----\n");

				if (comments.contains(comment.first))
					headerComment << separator << comments.at(comment.first);
				rawHeaderComment << separator << comment.second;
				firstComment	= false;
			}

	if (!headerComment.str().empty() || !rawHeaderComment.str().empty())
	{
		if (!headerComment.str().empty())
		{
			std::shared_ptr<UML::CommonStructure::Comment>	locationComment(std::make_shared<UML::CommonStructure::Comment>());

			locationComment->setBody(headerComment.str());
			element->addOwnedComment(locationComment);
			locationComment->addAnnotatedElement(element);
		}

		const SourceSpanKey elementLocation(config.getLocation(element));

		if (!elementLocation.filename.empty() && !rawHeaderComment.str().empty())
			config.extractLocalFlags(elementLocation.filename,
			  elementLocation.startLineNumber,
			  elementLocation.startColumnNumber,
			  elementLocation.endLineNumber,
			  elementLocation.endColumnNumber,
			  rawHeaderComment.str());
	}
}

void addLabelComment(std::shared_ptr<UML::CommonStructure::Element> element, const char * name)
{
	std::shared_ptr<UML::CommonStructure::Comment>	labelComment(std::make_shared<UML::CommonStructure::Comment>());

	labelComment->setBody(std::string("Label:  ") + name);
	element->addOwnedComment(labelComment);
	labelComment->addAnnotatedElement(element);
}

void addGotoComment(std::shared_ptr<UML::CommonStructure::Element> element, const char * name)
{
	std::shared_ptr<UML::CommonStructure::Comment>	labelComment(std::make_shared<UML::CommonStructure::Comment>());

	labelComment->setBody(std::string("Goto:  ") + name);
	element->addOwnedComment(labelComment);
	labelComment->addAnnotatedElement(element);
}

void addAttributeComment(std::shared_ptr<UML::CommonStructure::Element> element, llvm::ArrayRef<const clang::Attr *> attributes)
{
	std::shared_ptr<UML::CommonStructure::Comment>	attributeComment(std::make_shared<UML::CommonStructure::Comment>());
	std::stringstream		comment;

	comment << "Attributes:";

	for (const clang::Attr * attribute : attributes)
		comment << "\n  " << getAttributeKindString(attribute->getKind());

	attributeComment->setBody(comment.str());
	element->addOwnedComment(attributeComment);
	attributeComment->addAnnotatedElement(element);
}

} // namespace TreeParserComments
