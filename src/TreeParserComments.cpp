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

#include <llvm/Support/Debug.h>			// for debug logging

#include <clang/AST/Decl.h>
#include <clang/Basic/SourceLocation.h>

#include <filesystem>
#include <map>
#include <tuple>
#include <utility>
#include <iostream>

#define DEBUG_TYPE "TreeParserComment"

static std::map<std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>, std::string>	comments;

static void	mergeTypedefComment(std::shared_ptr<UML::Classification::Classifier> c, const std::string & tdString, bool isDirect);

bool appendLocationCommentOnce(std::shared_ptr<UML::CommonStructure::Element> element,
  const clang::FullSourceLoc & fullLocation,
  const std::string & label)
{
	std::shared_ptr<UML::CommonStructure::Comment>	locationComment(getLocationComment(element));
	std::string					filepath;

#if (0)
//
// Something like this _should_ just block non-complete definitions from being included in the locations, but
// it causes unlikely side-effects in the type definitions perhaps related to the way that the return value is
// used by VisitCXXRecordDecl.
//
	if (UMLConfig().isFullDefinitionLocation() && label.empty()) // i.e., if only including full definition and this is not...
		return !locationComment; // i.e., return true if we have not previously encountered this element's definition.
#endif

	if (fullLocation.getFileEntryRef())
	{
		if (UMLConfig().isCanonicalLocations())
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
		else if (UMLConfig().isFileOnlyLocations())
			filepath = std::filesystem::path(fullLocation.getFileEntryRef()->getName().str()).filename().string();
		else
			filepath = fullLocation.getFileEntryRef()->getName().str();
	}
	else
		filepath	= "<unspecified>";

	if (locationComment)
	{
		std::stringstream		ss;
		std::stringstream		newComment;

		newComment << filepath;

		if (!UMLConfig().isOmitLocationLine())
			newComment << ":" << fullLocation.getSpellingLineNumber() << ":" << fullLocation.getSpellingColumnNumber();

		if (locationComment->getBody().contains(newComment.str()))
			return false;

		ss << locationComment->getBody() << "\n  " << newComment.str() << label;

		locationComment->setBody(ss.str());
	}
	else
	{
		locationComment	= std::make_shared<UML::CommonStructure::Comment>();

		std::stringstream		ss;

		ss << COMMENT_START << "\n  " << filepath;

		if (!UMLConfig().isOmitLocationLine())
			ss << ":" << fullLocation.getSpellingLineNumber() << ":" << fullLocation.getSpellingColumnNumber() << label;

		locationComment->setBody(ss.str());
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

void mergeTypedefComment(std::shared_ptr<ClassTuple> tdClass,
  clang::TypedefNameDecl * declaration,
  const TreeParserVisitor * treeParser)
{
	std::stringstream		tdEntry;
	std::shared_ptr<ClassImpl>	c(std::get<2>(*tdClass));

	tdEntry << std::get<0>(*tdClass);

	const clang::FullSourceLoc &	fullLocation(treeParser->getContext()->getFullLoc(declaration->getBeginLoc()));
	std::string			filepath;

	if (fullLocation.getFileEntryRef())
	{
		if (UMLConfig().isCanonicalLocations())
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
		else if (UMLConfig().isFileOnlyLocations())
			filepath = std::filesystem::path(fullLocation.getFileEntryRef()->getName().str()).filename().string();
		else
			filepath = fullLocation.getFileEntryRef()->getName().str();
	}

	if (UMLConfig().isOmitLocationLine())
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

void recordComment(const std::string & filename,
  unsigned startLineNumber,
  unsigned startColumnNumber,
  unsigned endLineNumber,
  unsigned endColumnNumber,
  const std::string & comment)
{
	UMLConfig	config;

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

	if (!config.getElisionFlag() && !cleanComment.str().empty())
	{
		comments[std::make_tuple(filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber)] =
		  cleanComment.str();
	}
}

void addHeaderComment(std::shared_ptr<UML::CommonStructure::Element> element, const clang::FullSourceLoc & fullLocation)
{
	std::string		filename(fullLocation.getFileEntryRef() ?
				  fullLocation.getFileEntryRef()->getName().str() :
				  "<unspecified>");
	unsigned		lineNumber(fullLocation.getSpellingLineNumber());
	std::stringstream	headerComment;
	bool			firstComment(true);

	//
	// The 'comments' map stores entries as:
	//   pair<
	//     tuple<filename, startLineNumber, startColumnNumber, endLineNumber, endColumnNumber>,
	//     commentText
	//   >
	// The tuple identifies the full source span of a raw comment, and the string value is the
	// cleaned text recorded from that span.  Here we look for comments in the same file whose
	// ending line is adjacent to the declaration line so they can be attached as header comments.
	//
	for (const std::pair<std::tuple<std::string, unsigned, unsigned, unsigned, unsigned>, std::string> comment : comments)
{
std::cout << "Adding comment '" << std::get<0>(comment.first) << "/" << filename << "' " << std::get<3>(comment.first) << "/" << lineNumber << " '" << comment.second << std::endl;
		if (std::get<0>(comment.first) == filename &&
		  (std::get<3>(comment.first) == lineNumber ||
		    (std::get<3>(comment.first) < lineNumber && (std::get<3>(comment.first) + 1) == lineNumber)))
		{
			headerComment << (firstComment ? "" : "\n---- Next Comment ----\n") << comment.second;
			firstComment	= false;
		}
else std::cout << "----------------_> SKIPPING" << std::endl;
}

	if (!headerComment.str().empty())
	{
		std::shared_ptr<UML::CommonStructure::Comment>	locationComment(std::make_shared<UML::CommonStructure::Comment>());

		locationComment->setBody(headerComment.str());
		element->addOwnedComment(locationComment);
		locationComment->addAnnotatedElement(element);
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
	{
		comment << "\n  ";

		switch(attribute->getKind())
		{
		case clang::attr::Kind::AddressSpace:
			comment << "AddressSpace";
			break;
		case clang::attr::Kind::Allocating:
			comment << "Allocating";
			break;
		case clang::attr::Kind::AnnotateType:
			comment << "AnnotateType";
			break;
		case clang::attr::Kind::ArmAgnostic:
			comment << "ArmAgnostic";
			break;
		case clang::attr::Kind::ArmIn:
			comment << "ArmIn";
			break;
		case clang::attr::Kind::ArmInOut:
			comment << "ArmInOut";
			break;
		case clang::attr::Kind::ArmMveStrictPolymorphism:
			comment << "ArmMveStrictPolymorphism";
			break;
		case clang::attr::Kind::ArmOut:
			comment << "ArmOut";
			break;
		case clang::attr::Kind::ArmPreserves:
			comment << "ArmPreserves";
			break;
		case clang::attr::Kind::ArmStreaming:
			comment << "ArmStreaming";
			break;
		case clang::attr::Kind::ArmStreamingCompatible:
			comment << "ArmStreamingCompatible";
			break;
		case clang::attr::Kind::BTFTypeTag:
			comment << "BTFTypeTag";
			break;
		case clang::attr::Kind::Blocking:
			comment << "Blocking";
			break;
		case clang::attr::Kind::CFIUncheckedCallee:
			comment << "CFIUncheckedCallee";
			break;
		case clang::attr::Kind::CmseNSCall:
			comment << "CmseNSCall";
			break;
		case clang::attr::Kind::ExtVectorType:
			comment << "ExtVectorType";
			break;
		case clang::attr::Kind::HLSLContainedType:
			comment << "HLSLContainedType";
			break;
		case clang::attr::Kind::HLSLGroupSharedAddressSpace:
			comment << "HLSLGroupSharedAddressSpace";
			break;
		case clang::attr::Kind::HLSLROV:
			comment << "HLSLROV";
			break;
		case clang::attr::Kind::HLSLRawBuffer:
			comment << "HLSLRawBuffer";
			break;
		case clang::attr::Kind::HLSLResourceClass:
			comment << "HLSLResourceClass";
			break;
		case clang::attr::Kind::NoDeref:
			comment << "NoDeref";
			break;
		case clang::attr::Kind::NonAllocating:
			comment << "NonAllocating";
			break;
		case clang::attr::Kind::NonBlocking:
			comment << "NonBlocking";
			break;
		case clang::attr::Kind::ObjCGC:
			comment << "ObjCGC";
			break;
		case clang::attr::Kind::ObjCInertUnsafeUnretained:
			comment << "ObjCInertUnsafeUnretained";
			break;
		case clang::attr::Kind::ObjCKindOf:
			comment << "ObjCKindOf";
			break;
		case clang::attr::Kind::OpenCLConstantAddressSpace:
			comment << "OpenCLConstantAddressSpace";
			break;
		case clang::attr::Kind::OpenCLGenericAddressSpace:
			comment << "OpenCLGenericAddressSpace";
			break;
		case clang::attr::Kind::OpenCLGlobalAddressSpace:
			comment << "OpenCLGlobalAddressSpace";
			break;
		case clang::attr::Kind::OpenCLGlobalDeviceAddressSpace:
			comment << "OpenCLGlobalDeviceAddressSpace";
			break;
		case clang::attr::Kind::OpenCLGlobalHostAddressSpace:
			comment << "OpenCLGlobalHostAddressSpace";
			break;
		case clang::attr::Kind::OpenCLLocalAddressSpace:
			comment << "OpenCLLocalAddressSpace";
			break;
		case clang::attr::Kind::OpenCLPrivateAddressSpace:
			comment << "OpenCLPrivateAddressSpace";
			break;
		case clang::attr::Kind::PointerAuth:
			comment << "PointerAuth";
			break;
		case clang::attr::Kind::Ptr32:
			comment << "Ptr32";
			break;
		case clang::attr::Kind::Ptr64:
			comment << "Ptr64";
			break;
		case clang::attr::Kind::SPtr:
			comment << "SPtr";
			break;
		case clang::attr::Kind::TypeNonNull:
			comment << "TypeNonNull";
			break;
		case clang::attr::Kind::TypeNullUnspecified:
			comment << "TypeNullUnspecified";
			break;
		case clang::attr::Kind::TypeNullableResult:
			comment << "TypeNullableResult";
			break;
		case clang::attr::Kind::UPtr:
			comment << "UPtr";
			break;
		case clang::attr::Kind::FallThrough:
			comment << "FallThrough";
			break;
		case clang::attr::Kind::Likely:
			comment << "Likely";
			break;
		case clang::attr::Kind::MustTail:
			comment << "MustTail";
			break;
		case clang::attr::Kind::OpenCLUnrollHint:
			comment << "OpenCLUnrollHint";
			break;
		case clang::attr::Kind::Suppress:
			comment << "Suppress";
			break;
		case clang::attr::Kind::Unlikely:
			comment << "Unlikely";
			break;
		case clang::attr::Kind::NoMerge:
			comment << "NoMerge";
			break;
		case clang::attr::Kind::AArch64VectorPcs:
			comment << "AArch64VectorPcs";
			break;
		case clang::attr::Kind::AcquireHandle:
			comment << "AcquireHandle";
			break;
		case clang::attr::Kind::AnyX86NoCfCheck:
			comment << "AnyX86NoCfCheck";
			break;
		case clang::attr::Kind::CDecl:
			comment << "CDecl";
			break;
		case clang::attr::Kind::CountedBy:
			comment << "CountedBy";
			break;
		case clang::attr::Kind::CountedByOrNull:
			comment << "CountedByOrNull";
			break;
		case clang::attr::Kind::DeviceKernel:
			comment << "DeviceKernel";
			break;
		case clang::attr::Kind::FastCall:
			comment << "FastCall";
			break;
		case clang::attr::Kind::IntelOclBicc:
			comment << "IntelOclBicc";
			break;
		case clang::attr::Kind::LifetimeBound:
			comment << "LifetimeBound";
			break;
		case clang::attr::Kind::LifetimeCaptureBy:
			comment << "LifetimeCaptureBy";
			break;
		case clang::attr::Kind::MSABI:
			comment << "MSABI";
			break;
		case clang::attr::Kind::NSReturnsRetained:
			comment << "NSReturnsRetained";
			break;
		case clang::attr::Kind::ObjCOwnership:
			comment << "ObjCOwnership";
			break;
		case clang::attr::Kind::Pascal:
			comment << "Pascal";
			break;
		case clang::attr::Kind::Pcs:
			comment << "Pcs";
			break;
		case clang::attr::Kind::PreserveAll:
			comment << "PreserveAll";
			break;
		case clang::attr::Kind::PreserveMost:
			comment << "PreserveMost";
			break;
		case clang::attr::Kind::PreserveNone:
			comment << "PreserveNone";
			break;
		case clang::attr::Kind::RISCVVLSCC:
			comment << "RISCVVLSCC";
			break;
		case clang::attr::Kind::RISCVVectorCC:
			comment << "RISCVVectorCC";
			break;
		case clang::attr::Kind::RegCall:
			comment << "RegCall";
			break;
		case clang::attr::Kind::SizedBy:
			comment << "SizedBy";
			break;
		case clang::attr::Kind::SizedByOrNull:
			comment << "SizedByOrNull";
			break;
		case clang::attr::Kind::StdCall:
			comment << "StdCall";
			break;
		case clang::attr::Kind::SwiftAsyncCall:
			comment << "SwiftAsyncCall";
			break;
		case clang::attr::Kind::SwiftCall:
			comment << "SwiftCall";
			break;
		case clang::attr::Kind::SysVABI:
			comment << "SysVABI";
			break;
		case clang::attr::Kind::ThisCall:
			comment << "ThisCall";
			break;
		case clang::attr::Kind::TypeNullable:
			comment << "TypeNullable";
			break;
		case clang::attr::Kind::VectorCall:
			comment << "VectorCall";
			break;
		case clang::attr::Kind::HLSLParamModifier:
			comment << "HLSLParamModifier";
			break;
		case clang::attr::Kind::SwiftAsyncContext:
			comment << "SwiftAsyncContext";
			break;
		case clang::attr::Kind::SwiftContext:
			comment << "SwiftContext";
			break;
		case clang::attr::Kind::SwiftErrorResult:
			comment << "SwiftErrorResult";
			break;
		case clang::attr::Kind::SwiftIndirectResult:
			comment << "SwiftIndirectResult";
			break;
		case clang::attr::Kind::Annotate:
			comment << "Annotate";
			break;
		case clang::attr::Kind::CFConsumed:
			comment << "CFConsumed";
			break;
		case clang::attr::Kind::CarriesDependency:
			comment << "CarriesDependency";
			break;
		case clang::attr::Kind::NSConsumed:
			comment << "NSConsumed";
			break;
		case clang::attr::Kind::NonNull:
			comment << "NonNull";
			break;
		case clang::attr::Kind::OSConsumed:
			comment << "OSConsumed";
			break;
		case clang::attr::Kind::PassObjectSize:
			comment << "PassObjectSize";
			break;
		case clang::attr::Kind::ReleaseHandle:
			comment << "ReleaseHandle";
			break;
		case clang::attr::Kind::UseHandle:
			comment << "UseHandle";
			break;
		case clang::attr::Kind::AMDGPUMaxNumWorkGroups:
			comment << "AMDGPUMaxNumWorkGroups";
			break;
		case clang::attr::Kind::AMDGPUFlatWorkGroupSize:
			comment << "AMDGPUFlatWorkGroupSize";
			break;
		case clang::attr::Kind::AMDGPUNumSGPR:
			comment << "AMDGPUNumSGPR";
			break;
		case clang::attr::Kind::AMDGPUNumVGPR:
			comment << "AMDGPUNumVGPR";
			break;
		case clang::attr::Kind::AMDGPUWavesPerEU:
			comment << "AMDGPUWavesPerEU";
			break;
		case clang::attr::Kind::ARMInterrupt:
			comment << "ARMInterrupt";
			break;
		case clang::attr::Kind::ARMInterruptSaveFP:
			comment << "ARMInterruptSaveFP";
			break;
		case clang::attr::Kind::ARMSaveFP:
			comment << "ARMSaveFP";
			break;
		case clang::attr::Kind::AVRInterrupt:
			comment << "AVRInterrupt";
			break;
		case clang::attr::Kind::AVRSignal:
			comment << "AVRSignal";
			break;
		case clang::attr::Kind::AcquireCapability:
			comment << "AcquireCapability";
			break;
		case clang::attr::Kind::AcquiredAfter:
			comment << "AcquiredAfter";
			break;
		case clang::attr::Kind::AcquiredBefore:
			comment << "AcquiredBefore";
			break;
		case clang::attr::Kind::AlignMac68k:
			comment << "AlignMac68k";
			break;
		case clang::attr::Kind::AlignNatural:
			comment << "AlignNatural";
			break;
		case clang::attr::Kind::Aligned:
			comment << "Aligned";
			break;
		case clang::attr::Kind::AllocAlign:
			comment << "AllocAlign";
			break;
		case clang::attr::Kind::AllocSize:
			comment << "AllocSize";
			break;
		case clang::attr::Kind::AlwaysDestroy:
			comment << "AlwaysDestroy";
			break;
		case clang::attr::Kind::AlwaysInline:
			comment << "AlwaysInline";
			break;
		case clang::attr::Kind::AnalyzerNoReturn:
			comment << "AnalyzerNoReturn";
			break;
		case clang::attr::Kind::AnyX86Interrupt:
			comment << "AnyX86Interrupt";
			break;
		case clang::attr::Kind::AnyX86NoCallerSavedRegisters:
			comment << "AnyX86NoCallerSavedRegisters";
			break;
		case clang::attr::Kind::ArcWeakrefUnavailable:
			comment << "ArcWeakrefUnavailable";
			break;
		case clang::attr::Kind::ArgumentWithTypeTag:
			comment << "ArgumentWithTypeTag";
			break;
		case clang::attr::Kind::ArmBuiltinAlias:
			comment << "ArmBuiltinAlias";
			break;
		case clang::attr::Kind::Artificial:
			comment << "Artificial";
			break;
		case clang::attr::Kind::AsmLabel:
			comment << "AsmLabel";
			break;
		case clang::attr::Kind::AssertCapability:
			comment << "AssertCapability";
			break;
		case clang::attr::Kind::AssumeAligned:
			comment << "AssumeAligned";
			break;
		case clang::attr::Kind::Availability:
			comment << "Availability";
			break;
		case clang::attr::Kind::BPFFastCall:
			comment << "BPFFastCall";
			break;
		case clang::attr::Kind::BPFPreserveAccessIndex:
			comment << "BPFPreserveAccessIndex";
			break;
		case clang::attr::Kind::BTFDeclTag:
			comment << "BTFDeclTag";
			break;
		case clang::attr::Kind::Blocks:
			comment << "Blocks";
			break;
		case clang::attr::Kind::Builtin:
			comment << "Builtin";
			break;
		case clang::attr::Kind::C11NoReturn:
			comment << "C11NoReturn";
			break;
		case clang::attr::Kind::CFAuditedTransfer:
			comment << "CFAuditedTransfer";
			break;
		case clang::attr::Kind::CFGuard:
			comment << "CFGuard";
			break;
		case clang::attr::Kind::CFICanonicalJumpTable:
			comment << "CFICanonicalJumpTable";
			break;
		case clang::attr::Kind::CFReturnsNotRetained:
			comment << "CFReturnsNotRetained";
			break;
		case clang::attr::Kind::CFReturnsRetained:
			comment << "CFReturnsRetained";
			break;
		case clang::attr::Kind::CFUnknownTransfer:
			comment << "CFUnknownTransfer";
			break;
		case clang::attr::Kind::CPUDispatch:
			comment << "CPUDispatch";
			break;
		case clang::attr::Kind::CPUSpecific:
			comment << "CPUSpecific";
			break;
		case clang::attr::Kind::CUDAConstant:
			comment << "CUDAConstant";
			break;
		case clang::attr::Kind::CUDADevice:
			comment << "CUDADevice";
			break;
		case clang::attr::Kind::CUDADeviceBuiltinSurfaceType:
			comment << "CUDADeviceBuiltinSurfaceType";
			break;
		case clang::attr::Kind::CUDADeviceBuiltinTextureType:
			comment << "CUDADeviceBuiltinTextureType";
			break;
		case clang::attr::Kind::CUDAGridConstant:
			comment << "CUDAGridConstant";
			break;
		case clang::attr::Kind::CUDAGlobal:
			comment << "CUDAGlobal";
			break;
		case clang::attr::Kind::CUDAHost:
			comment << "CUDAHost";
			break;
		case clang::attr::Kind::CUDAInvalidTarget:
			comment << "CUDAInvalidTarget";
			break;
		case clang::attr::Kind::CUDALaunchBounds:
			comment << "CUDALaunchBounds";
			break;
		case clang::attr::Kind::CUDAShared:
			comment << "CUDAShared";
			break;
		case clang::attr::Kind::CXX11NoReturn:
			comment << "CXX11NoReturn";
			break;
		case clang::attr::Kind::CallableWhen:
			comment << "CallableWhen";
			break;
		case clang::attr::Kind::Callback:
			comment << "Callback";
			break;
		case clang::attr::Kind::Capability:
			comment << "Capability";
			break;
		case clang::attr::Kind::CapturedRecord:
			comment << "CapturedRecord";
			break;
		case clang::attr::Kind::Cleanup:
			comment << "Cleanup";
			break;
		case clang::attr::Kind::ClspvLibclcBuiltin:
			comment << "ClspvLibclcBuiltin";
			break;
		case clang::attr::Kind::CmseNSEntry:
			comment << "CmseNSEntry";
			break;
		case clang::attr::Kind::CodeSeg:
			comment << "CodeSeg";
			break;
		case clang::attr::Kind::Cold:
			comment << "Cold";
			break;
		case clang::attr::Kind::Common:
			comment << "Common";
			break;
		case clang::attr::Kind::Const:
			comment << "Const";
			break;
		case clang::attr::Kind::ConstInit:
			comment << "ConstInit";
			break;
		case clang::attr::Kind::Constructor:
			comment << "Constructor";
			break;
		case clang::attr::Kind::Consumable:
			comment << "Consumable";
			break;
		case clang::attr::Kind::ConsumableAutoCast:
			comment << "ConsumableAutoCast";
			break;
		case clang::attr::Kind::ConsumableSetOnRead:
			comment << "ConsumableSetOnRead";
			break;
		case clang::attr::Kind::Convergent:
			comment << "Convergent";
			break;
		case clang::attr::Kind::CoroAwaitElidable:
			comment << "CoroAwaitElidable";
			break;
		case clang::attr::Kind::CoroAwaitElidableArgument:
			comment << "CoroAwaitElidableArgument";
			break;
		case clang::attr::Kind::DLLExport:
			comment << "DLLExport";
			break;
		case clang::attr::Kind::DLLExportStaticLocal:
			comment << "DLLExportStaticLocal";
			break;
		case clang::attr::Kind::DLLImport:
			comment << "DLLImport";
			break;
		case clang::attr::Kind::DLLImportStaticLocal:
			comment << "DLLImportStaticLocal";
			break;
		case clang::attr::Kind::Deprecated:
			comment << "Deprecated";
			break;
		case clang::attr::Kind::Destructor:
			comment << "Destructor";
			break;
		case clang::attr::Kind::DiagnoseAsBuiltin:
			comment << "DiagnoseAsBuiltin";
			break;
		case clang::attr::Kind::DiagnoseIf:
			comment << "DiagnoseIf";
			break;
		case clang::attr::Kind::DisableSanitizerInstrumentation:
			comment << "DisableSanitizerInstrumentation";
			break;
		case clang::attr::Kind::DisableTailCalls:
			comment << "DisableTailCalls";
			break;
		case clang::attr::Kind::EmptyBases:
			comment << "EmptyBases";
			break;
		case clang::attr::Kind::EnableIf:
			comment << "EnableIf";
			break;
		case clang::attr::Kind::EnforceTCB:
			comment << "EnforceTCB";
			break;
		case clang::attr::Kind::EnforceTCBLeaf:
			comment << "EnforceTCBLeaf";
			break;
		case clang::attr::Kind::EnumExtensibility:
			comment << "EnumExtensibility";
			break;
		case clang::attr::Kind::Error:
			comment << "Error";
			break;
		case clang::attr::Kind::ExcludeFromExplicitInstantiation:
			comment << "ExcludeFromExplicitInstantiation";
			break;
		case clang::attr::Kind::ExplicitInit:
			comment << "ExplicitInit";
			break;
		case clang::attr::Kind::ExternalSourceSymbol:
			comment << "ExternalSourceSymbol";
			break;
		case clang::attr::Kind::Final:
			comment << "Final";
			break;
		case clang::attr::Kind::FlagEnum:
			comment << "FlagEnum";
			break;
		case clang::attr::Kind::Flatten:
			comment << "Flatten";
			break;
		case clang::attr::Kind::Format:
			comment << "Format";
			break;
		case clang::attr::Kind::FormatMatches:
			comment << "FormatMatches";
			break;
		case clang::attr::Kind::FormatArg:
			comment << "FormatArg";
			break;
		case clang::attr::Kind::GNUInline:
			comment << "GNUInline";
			break;
		case clang::attr::Kind::GuardedBy:
			comment << "GuardedBy";
			break;
		case clang::attr::Kind::GuardedVar:
			comment << "GuardedVar";
			break;
		case clang::attr::Kind::HIPManaged:
			comment << "HIPManaged";
			break;
		case clang::attr::Kind::Hot:
			comment << "Hot";
			break;
		case clang::attr::Kind::IBAction:
			comment << "IBAction";
			break;
		case clang::attr::Kind::IBOutlet:
			comment << "IBOutlet";
			break;
		case clang::attr::Kind::IBOutletCollection:
			comment << "IBOutletCollection";
			break;
		case clang::attr::Kind::InferredNoReturn:
			comment << "InferredNoReturn";
			break;
		case clang::attr::Kind::InitPriority:
			comment << "InitPriority";
			break;
		case clang::attr::Kind::InternalLinkage:
			comment << "InternalLinkage";
			break;
		case clang::attr::Kind::LTOVisibilityPublic:
			comment << "LTOVisibilityPublic";
			break;
		case clang::attr::Kind::LayoutVersion:
			comment << "LayoutVersion";
			break;
		case clang::attr::Kind::Leaf:
			comment << "Leaf";
			break;
		case clang::attr::Kind::LockReturned:
			comment << "LockReturned";
			break;
		case clang::attr::Kind::LocksExcluded:
			comment << "LocksExcluded";
			break;
		case clang::attr::Kind::M68kInterrupt:
			comment << "M68kInterrupt";
			break;
		case clang::attr::Kind::MIGServerRoutine:
			comment << "MIGServerRoutine";
			break;
		case clang::attr::Kind::MSAllocator:
			comment << "MSAllocator";
			break;
		case clang::attr::Kind::MSInheritance:
			comment << "MSInheritance";
			break;
		case clang::attr::Kind::MSNoVTable:
			comment << "MSNoVTable";
			break;
		case clang::attr::Kind::MSP430Interrupt:
			comment << "MSP430Interrupt";
			break;
		case clang::attr::Kind::MSStruct:
			comment << "MSStruct";
			break;
		case clang::attr::Kind::MSVtorDisp:
			comment << "MSVtorDisp";
			break;
		case clang::attr::Kind::MaxFieldAlignment:
			comment << "MaxFieldAlignment";
			break;
		case clang::attr::Kind::MayAlias:
			comment << "MayAlias";
			break;
		case clang::attr::Kind::MicroMips:
			comment << "MicroMips";
			break;
		case clang::attr::Kind::MinSize:
			comment << "MinSize";
			break;
		case clang::attr::Kind::MinVectorWidth:
			comment << "MinVectorWidth";
			break;
		case clang::attr::Kind::Mips16:
			comment << "Mips16";
			break;
		case clang::attr::Kind::MipsInterrupt:
			comment << "MipsInterrupt";
			break;
		case clang::attr::Kind::MipsLongCall:
			comment << "MipsLongCall";
			break;
		case clang::attr::Kind::MipsShortCall:
			comment << "MipsShortCall";
			break;
		case clang::attr::Kind::NSConsumesSelf:
			comment << "NSConsumesSelf";
			break;
		case clang::attr::Kind::NSErrorDomain:
			comment << "NSErrorDomain";
			break;
		case clang::attr::Kind::NSReturnsAutoreleased:
			comment << "NSReturnsAutoreleased";
			break;
		case clang::attr::Kind::NSReturnsNotRetained:
			comment << "NSReturnsNotRetained";
			break;
		case clang::attr::Kind::Naked:
			comment << "Naked";
			break;
		case clang::attr::Kind::NoAlias:
			comment << "NoAlias";
			break;
		case clang::attr::Kind::NoCommon:
			comment << "NoCommon";
			break;
		case clang::attr::Kind::NoConvergent:
			comment << "NoConvergent";
			break;
		case clang::attr::Kind::NoDebug:
			comment << "NoDebug";
			break;
		case clang::attr::Kind::NoDestroy:
			comment << "NoDestroy";
			break;
		case clang::attr::Kind::NoDuplicate:
			comment << "NoDuplicate";
			break;
		case clang::attr::Kind::NoInline:
			comment << "NoInline";
			break;
		case clang::attr::Kind::NoInstrumentFunction:
			comment << "NoInstrumentFunction";
			break;
		case clang::attr::Kind::NoMicroMips:
			comment << "NoMicroMips";
			break;
		case clang::attr::Kind::NoMips16:
			comment << "NoMips16";
			break;
		case clang::attr::Kind::NoProfileFunction:
			comment << "NoProfileFunction";
			break;
		case clang::attr::Kind::NoReturn:
			comment << "NoReturn";
			break;
		case clang::attr::Kind::NoSanitize:
			comment << "NoSanitize";
			break;
		case clang::attr::Kind::NoSpecializations:
			comment << "NoSpecializations";
			break;
		case clang::attr::Kind::NoSpeculativeLoadHardening:
			comment << "NoSpeculativeLoadHardening";
			break;
		case clang::attr::Kind::NoSplitStack:
			comment << "NoSplitStack";
			break;
		case clang::attr::Kind::NoStackProtector:
			comment << "NoStackProtector";
			break;
		case clang::attr::Kind::NoThreadSafetyAnalysis:
			comment << "NoThreadSafetyAnalysis";
			break;
		case clang::attr::Kind::NoThrow:
			comment << "NoThrow";
			break;
		case clang::attr::Kind::NoTrivialAutoVarInit:
			comment << "NoTrivialAutoVarInit";
			break;
		case clang::attr::Kind::NoUniqueAddress:
			comment << "NoUniqueAddress";
			break;
		case clang::attr::Kind::NoUwtable:
			comment << "NoUwtable";
			break;
		case clang::attr::Kind::NonString:
			comment << "NonString";
			break;
		case clang::attr::Kind::NotTailCalled:
			comment << "NotTailCalled";
			break;
		case clang::attr::Kind::OMPAllocateDecl:
			comment << "OMPAllocateDecl";
			break;
		case clang::attr::Kind::OMPAssume:
			comment << "OMPAssume";
			break;
		case clang::attr::Kind::OMPCaptureNoInit:
			comment << "OMPCaptureNoInit";
			break;
		case clang::attr::Kind::OMPDeclareTargetDecl:
			comment << "OMPDeclareTargetDecl";
			break;
		case clang::attr::Kind::OMPDeclareVariant:
			comment << "OMPDeclareVariant";
			break;
		case clang::attr::Kind::OMPThreadPrivateDecl:
			comment << "OMPThreadPrivateDecl";
			break;
		case clang::attr::Kind::OSConsumesThis:
			comment << "OSConsumesThis";
			break;
		case clang::attr::Kind::OSReturnsNotRetained:
			comment << "OSReturnsNotRetained";
			break;
		case clang::attr::Kind::OSReturnsRetained:
			comment << "OSReturnsRetained";
			break;
		case clang::attr::Kind::OSReturnsRetainedOnNonZero:
			comment << "OSReturnsRetainedOnNonZero";
			break;
		case clang::attr::Kind::OSReturnsRetainedOnZero:
			comment << "OSReturnsRetainedOnZero";
			break;
		case clang::attr::Kind::ObjCBridge:
			comment << "ObjCBridge";
			break;
		case clang::attr::Kind::ObjCBridgeMutable:
			comment << "ObjCBridgeMutable";
			break;
		case clang::attr::Kind::ObjCBridgeRelated:
			comment << "ObjCBridgeRelated";
			break;
		case clang::attr::Kind::ObjCException:
			comment << "ObjCException";
			break;
		case clang::attr::Kind::ObjCExplicitProtocolImpl:
			comment << "ObjCExplicitProtocolImpl";
			break;
		case clang::attr::Kind::ObjCExternallyRetained:
			comment << "ObjCExternallyRetained";
			break;
		case clang::attr::Kind::ObjCIndependentClass:
			comment << "ObjCIndependentClass";
			break;
		case clang::attr::Kind::ObjCMethodFamily:
			comment << "ObjCMethodFamily";
			break;
		case clang::attr::Kind::ObjCNSObject:
			comment << "ObjCNSObject";
			break;
		case clang::attr::Kind::ObjCPreciseLifetime:
			comment << "ObjCPreciseLifetime";
			break;
		case clang::attr::Kind::ObjCRequiresPropertyDefs:
			comment << "ObjCRequiresPropertyDefs";
			break;
		case clang::attr::Kind::ObjCRequiresSuper:
			comment << "ObjCRequiresSuper";
			break;
		case clang::attr::Kind::ObjCReturnsInnerPointer:
			comment << "ObjCReturnsInnerPointer";
			break;
		case clang::attr::Kind::ObjCRootClass:
			comment << "ObjCRootClass";
			break;
		case clang::attr::Kind::ObjCSubclassingRestricted:
			comment << "ObjCSubclassingRestricted";
			break;
		case clang::attr::Kind::OpenACCRoutineAnnot:
			comment << "OpenACCRoutineAnnot";
			break;
		case clang::attr::Kind::OpenACCRoutineDecl:
			comment << "OpenACCRoutineDecl";
			break;
		case clang::attr::Kind::OpenCLIntelReqdSubGroupSize:
			comment << "OpenCLIntelReqdSubGroupSize";
			break;
		case clang::attr::Kind::OptimizeNone:
			comment << "OptimizeNone";
			break;
		case clang::attr::Kind::Override:
			comment << "Override";
			break;
		case clang::attr::Kind::Owner:
			comment << "Owner";
			break;
		case clang::attr::Kind::Ownership:
			comment << "Ownership";
			break;
		case clang::attr::Kind::Packed:
			comment << "Packed";
			break;
		case clang::attr::Kind::ParamTypestate:
			comment << "ParamTypestate";
			break;
		case clang::attr::Kind::PatchableFunctionEntry:
			comment << "PatchableFunctionEntry";
			break;
		case clang::attr::Kind::Pointer:
			comment << "Pointer";
			break;
		case clang::attr::Kind::PragmaClangBSSSection:
			comment << "PragmaClangBSSSection";
			break;
		case clang::attr::Kind::PragmaClangDataSection:
			comment << "PragmaClangDataSection";
			break;
		case clang::attr::Kind::PragmaClangRelroSection:
			comment << "PragmaClangRelroSection";
			break;
		case clang::attr::Kind::PragmaClangRodataSection:
			comment << "PragmaClangRodataSection";
			break;
		case clang::attr::Kind::PragmaClangTextSection:
			comment << "PragmaClangTextSection";
			break;
		case clang::attr::Kind::PreferredName:
			comment << "PreferredName";
			break;
		case clang::attr::Kind::PtGuardedBy:
			comment << "PtGuardedBy";
			break;
		case clang::attr::Kind::PtGuardedVar:
			comment << "PtGuardedVar";
			break;
		case clang::attr::Kind::Pure:
			comment << "Pure";
			break;
		case clang::attr::Kind::RISCVInterrupt:
			comment << "RISCVInterrupt";
			break;
		case clang::attr::Kind::RandomizeLayout:
			comment << "RandomizeLayout";
			break;
		case clang::attr::Kind::ReadOnlyPlacement:
			comment << "ReadOnlyPlacement";
			break;
		case clang::attr::Kind::ReentrantCapability:
			comment << "ReentrantCapability";
			break;
		case clang::attr::Kind::Reinitializes:
			comment << "Reinitializes";
			break;
		case clang::attr::Kind::ReleaseCapability:
			comment << "ReleaseCapability";
			break;
		case clang::attr::Kind::Replaceable:
			comment << "Replaceable";
			break;
		case clang::attr::Kind::ReqdWorkGroupSize:
			comment << "ReqdWorkGroupSize";
			break;
		case clang::attr::Kind::RequiresCapability:
			comment << "RequiresCapability";
			break;
		case clang::attr::Kind::Restrict:
			comment << "Restrict";
			break;
		case clang::attr::Kind::Retain:
			comment << "Retain";
			break;
		case clang::attr::Kind::ReturnTypestate:
			comment << "ReturnTypestate";
			break;
		case clang::attr::Kind::ReturnsNonNull:
			comment << "ReturnsNonNull";
			break;
		case clang::attr::Kind::ReturnsTwice:
			comment << "ReturnsTwice";
			break;
		case clang::attr::Kind::SYCLKernelEntryPoint:
			comment << "SYCLKernelEntryPoint";
			break;
		case clang::attr::Kind::SYCLSpecialClass:
			comment << "SYCLSpecialClass";
			break;
		case clang::attr::Kind::ScopedLockable:
			comment << "ScopedLockable";
			break;
		case clang::attr::Kind::Section:
			comment << "Section";
			break;
		case clang::attr::Kind::SelectAny:
			comment << "SelectAny";
			break;
		case clang::attr::Kind::Sentinel:
			comment << "Sentinel";
			break;
		case clang::attr::Kind::SetTypestate:
			comment << "SetTypestate";
			break;
		case clang::attr::Kind::SpeculativeLoadHardening:
			comment << "SpeculativeLoadHardening";
			break;
		case clang::attr::Kind::StandaloneDebug:
			comment << "StandaloneDebug";
			break;
		case clang::attr::Kind::StrictFP:
			comment << "StrictFP";
			break;
		case clang::attr::Kind::SwiftAsync:
			comment << "SwiftAsync";
			break;
		case clang::attr::Kind::SwiftAsyncError:
			comment << "SwiftAsyncError";
			break;
		case clang::attr::Kind::SwiftAsyncName:
			comment << "SwiftAsyncName";
			break;
		case clang::attr::Kind::SwiftAttr:
			comment << "SwiftAttr";
			break;
		case clang::attr::Kind::SwiftBridge:
			comment << "SwiftBridge";
			break;
		case clang::attr::Kind::SwiftBridgedTypedef:
			comment << "SwiftBridgedTypedef";
			break;
		case clang::attr::Kind::SwiftError:
			comment << "SwiftError";
			break;
		case clang::attr::Kind::SwiftName:
			comment << "SwiftName";
			break;
		case clang::attr::Kind::SwiftNewType:
			comment << "SwiftNewType";
			break;
		case clang::attr::Kind::SwiftPrivate:
			comment << "SwiftPrivate";
			break;
		case clang::attr::Kind::TLSModel:
			comment << "TLSModel";
			break;
		case clang::attr::Kind::Target:
			comment << "Target";
			break;
		case clang::attr::Kind::TargetClones:
			comment << "TargetClones";
			break;
		case clang::attr::Kind::TestTypestate:
			comment << "TestTypestate";
			break;
		case clang::attr::Kind::TransparentUnion:
			comment << "TransparentUnion";
			break;
		case clang::attr::Kind::TrivialABI:
			comment << "TrivialABI";
			break;
		case clang::attr::Kind::TriviallyRelocatable:
			comment << "TriviallyRelocatable";
			break;
		case clang::attr::Kind::TryAcquireCapability:
			comment << "TryAcquireCapability";
			break;
		case clang::attr::Kind::TypeTagForDatatype:
			comment << "TypeTagForDatatype";
			break;
		case clang::attr::Kind::TypeVisibility:
			comment << "TypeVisibility";
			break;
		case clang::attr::Kind::Unavailable:
			comment << "Unavailable";
			break;
		case clang::attr::Kind::Uninitialized:
			comment << "Uninitialized";
			break;
		case clang::attr::Kind::Unused:
			comment << "Unused";
			break;
		case clang::attr::Kind::Used:
			comment << "Used";
			break;
		case clang::attr::Kind::UsingIfExists:
			comment << "UsingIfExists";
			break;
		case clang::attr::Kind::Uuid:
			comment << "Uuid";
			break;
		case clang::attr::Kind::VTablePointerAuthentication:
			comment << "VTablePointerAuthentication";
			break;
		case clang::attr::Kind::VecReturn:
			comment << "VecReturn";
			break;
		case clang::attr::Kind::VecTypeHint:
			comment << "VecTypeHint";
			break;
		case clang::attr::Kind::Visibility:
			comment << "Visibility";
			break;
		case clang::attr::Kind::WarnUnused:
			comment << "WarnUnused";
			break;
		case clang::attr::Kind::WarnUnusedResult:
			comment << "WarnUnusedResult";
			break;
		case clang::attr::Kind::Weak:
			comment << "Weak";
			break;
		case clang::attr::Kind::WeakImport:
			comment << "WeakImport";
			break;
		case clang::attr::Kind::WeakRef:
			comment << "WeakRef";
			break;
		case clang::attr::Kind::WebAssemblyExportName:
			comment << "WebAssemblyExportName";
			break;
		case clang::attr::Kind::WebAssemblyImportModule:
			comment << "WebAssemblyImportModule";
			break;
		case clang::attr::Kind::WebAssemblyImportName:
			comment << "WebAssemblyImportName";
			break;
		case clang::attr::Kind::WorkGroupSizeHint:
			comment << "WorkGroupSizeHint";
			break;
		case clang::attr::Kind::X86ForceAlignArgPointer:
			comment << "X86ForceAlignArgPointer";
			break;
		case clang::attr::Kind::XRayInstrument:
			comment << "XRayInstrument";
			break;
		case clang::attr::Kind::XRayLogArgs:
			comment << "XRayLogArgs";
			break;
		case clang::attr::Kind::AbiTag:
			comment << "AbiTag";
			break;
		case clang::attr::Kind::Alias:
			comment << "Alias";
			break;
		case clang::attr::Kind::AlignValue:
			comment << "AlignValue";
			break;
		case clang::attr::Kind::BuiltinAlias:
			comment << "BuiltinAlias";
			break;
		case clang::attr::Kind::CalledOnce:
			comment << "CalledOnce";
			break;
		case clang::attr::Kind::IFunc:
			comment << "IFunc";
			break;
		case clang::attr::Kind::InitSeg:
			comment << "InitSeg";
			break;
		case clang::attr::Kind::LoaderUninitialized:
			comment << "LoaderUninitialized";
			break;
		case clang::attr::Kind::LoopHint:
			comment << "LoopHint";
			break;
		case clang::attr::Kind::Mode:
			comment << "Mode";
			break;
		case clang::attr::Kind::NoBuiltin:
			comment << "NoBuiltin";
			break;
		case clang::attr::Kind::NoEscape:
			comment << "NoEscape";
			break;
		case clang::attr::Kind::OMPCaptureKind:
			comment << "OMPCaptureKind";
			break;
		case clang::attr::Kind::OMPDeclareSimdDecl:
			comment << "OMPDeclareSimdDecl";
			break;
		case clang::attr::Kind::OMPReferencedVar:
			comment << "OMPReferencedVar";
			break;
		case clang::attr::Kind::ObjCBoxable:
			comment << "ObjCBoxable";
			break;
		case clang::attr::Kind::ObjCClassStub:
			comment << "ObjCClassStub";
			break;
		case clang::attr::Kind::ObjCDesignatedInitializer:
			comment << "ObjCDesignatedInitializer";
			break;
		case clang::attr::Kind::ObjCDirect:
			comment << "ObjCDirect";
			break;
		case clang::attr::Kind::ObjCDirectMembers:
			comment << "ObjCDirectMembers";
			break;
		case clang::attr::Kind::ObjCNonLazyClass:
			comment << "ObjCNonLazyClass";
			break;
		case clang::attr::Kind::ObjCNonRuntimeProtocol:
			comment << "ObjCNonRuntimeProtocol";
			break;
		case clang::attr::Kind::ObjCRuntimeName:
			comment << "ObjCRuntimeName";
			break;
		case clang::attr::Kind::ObjCRuntimeVisible:
			comment << "ObjCRuntimeVisible";
			break;
		case clang::attr::Kind::OpenCLAccess:
			comment << "OpenCLAccess";
			break;
		case clang::attr::Kind::Overloadable:
			comment << "Overloadable";
			break;
		case clang::attr::Kind::RootSignature:
			comment << "RootSignature";
			break;
		case clang::attr::Kind::SwiftNullability:
			comment << "SwiftNullability";
			break;
		case clang::attr::Kind::SwiftObjCMembers:
			comment << "SwiftObjCMembers";
			break;
		case clang::attr::Kind::SwiftType:
			comment << "SwiftType";
			break;
		case clang::attr::Kind::SwiftVersionedAddition:
			comment << "SwiftVersionedAddition";
			break;
		case clang::attr::Kind::SwiftVersionedRemoval:
			comment << "SwiftVersionedRemoval";
			break;
		case clang::attr::Kind::Thread:
			comment << "Thread";
			break;
		default:
			comment << "Unknown attribute";
			break;
		}
	}

	attributeComment->setBody(comment.str());
	element->addOwnedComment(attributeComment);
	attributeComment->addAnnotatedElement(element);
}
