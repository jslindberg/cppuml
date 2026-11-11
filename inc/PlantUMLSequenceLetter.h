// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Sequence diagram output letter declaration
// Date:     19 April 2026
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
#ifndef PLANTUMLSEQUENCELETTER_H
#define PLANTUMLSEQUENCELETTER_H

#include "UMLExporter.h"
#include "UMLLetter.h"

#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class UMLConfig;

namespace UML
{
	namespace Classification
	{
		class Operation;
	}
	namespace CommonStructure
	{
		class Comment;
		class NamedElement;
	}
	namespace StructuredClassifiers
	{
		class Class;
	}
}

namespace UML
{
	namespace Interactions
	{
		class Message;
		class MessageOccurrenceSpecification;
		class InteractionFragment;
		class CombinedFragment;
	}
}

class PlantUMLSequenceLetter : public UMLLetter
{
public:
	//
	// Construct the sequence-diagram letter with the shared export context and specification.
	//
	PlantUMLSequenceLetter(const UMLExportContext & context,
	  const LetterSpec & spec);

	//
	// Write the complete PlantUML sequence diagram for this letter specification.
	//
	void	writeUML(void) const override;
private:
	struct SequenceDiagram
	{
		std::stringstream							outClasses;
		std::stringstream							outMessages;
		std::set<std::shared_ptr<const UML::StructuredClassifiers::Class>>	drawnClasses;
		std::unordered_set<std::string>					drawnClassAliases;
		std::unordered_map<std::string, std::shared_ptr<const UML::StructuredClassifiers::Class>> drawnClassesByQualifiedName;
		std::vector<std::string>						recursionStack;
		std::shared_ptr<const UML::CommonStructure::NamedElement>		initialClass;
		const UMLConfig &							config;
		unsigned								descent = 0;

		//
		// Initialize the per-diagram state bundle with the active configuration.
		//
		SequenceDiagram(const UMLConfig & _config) : config(_config) {}

		void			trackClass(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c,
					  const std::string & qualifiedName,
					  const std::string & alias)
					{
						if (!c)
							return;

						drawnClasses.insert(c);
						drawnClassAliases.insert(alias);
						drawnClassesByQualifiedName[qualifiedName] = c;
					}
	};

	//
	// Normalize special receiver placeholder names into the pseudoclass names used in output.
	//
	void			fixReceiverName(std::string & name) const;
	//
	// Emit the PlantUML participant/class declaration for one sequence participant.
	//
	void			drawSequenceClass(std::stringstream & outClasses,
				  const std::string & name,
				  const std::string & alias,
				  const std::string & typedefs) const;
	//
	// Test whether a receiver name already corresponds to a class drawn in the sequence diagram.
	//
	bool			isSequenceClassDrawn(const std::string & name,
				  const SequenceDiagram & diagram) const;
	//
	// Resolve a receiver name to the concrete UML class to use for sequence rendering.
	//
	std::tuple<std::shared_ptr<const UML::StructuredClassifiers::Class>, bool>
				findActualReceiver(const std::string & receiverName,
				  const SequenceDiagram & diagram) const;
	//
	// Build a stable PlantUML alias from a qualified participant name.
	//
	const std::string	buildAliasFromName(const std::string & name) const;
	// Referenced operation owners can exist outside the exported class collection.
	std::string		qualifiedNameForClass(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c) const;
	std::string		aliasForClass(const std::shared_ptr<const UML::StructuredClassifiers::Class> & c) const;
	std::string		buildRecursionKey(const std::string & className,
				  const std::shared_ptr<const UML::Classification::Operation> & op) const;
	//
	// Draw one function activation and recursively expand its message flow when permitted.
	//
	bool			drawFunction(SequenceDiagram & diagram,
				  const std::vector<std::shared_ptr<UML::StructuredClassifiers::Class>> & classes,
				  const std::string & className,
				  const std::string & classAlias,
				  const std::string & returnAlias,
				  const std::string & returnOp,
				  const std::shared_ptr<const UML::Classification::Operation> op,
				  bool isFirst) const;
	//
	// Build the qualified identifier used to match a function request against a UML operation.
	//
	std::string		buildQualifiedFunctionIdentifier(const std::string & className,
				  const std::shared_ptr<const UML::Classification::Operation> op) const;
	//
	// Test whether the recursion guard stack already contains the named function.
	//
	bool			ifStackContains(const std::vector<std::string> & recursionStack,
				  const std::string & name) const;
	//
	// Expand a message occurrence into the called function and any nested statements it owns.
	//
	void			extractFunction(SequenceDiagram & diagram,
				  std::shared_ptr<UML::Interactions::MessageOccurrenceSpecification> event,
				  std::shared_ptr<UML::Interactions::Message> message,
				  const std::string & classAlias) const;
	//
	// Walk ordered fragments, rendering send occurrences and recursively visiting blocks.
	//
	bool			extractStatements(SequenceDiagram & diagram,
				  const std::string & classAlias,
				  const std::string & returnAlias,
				  const std::string & returnOp,
				  const std::vector<std::shared_ptr<UML::Interactions::InteractionFragment>> &fragments) const;
	//
	// Render a CombinedFragment and its ordered operand contents.
	//
	bool			extractBlock(SequenceDiagram & diagram,
				  std::shared_ptr<UML::Interactions::CombinedFragment> cf,
				  const std::string & classAlias,
				  const std::string & returnAlias,
				  const std::string & returnOp) const;
	//
	// Emit attached comments as PlantUML notes within the sequence diagram.
	//
	void			addSequenceComments
				  (const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
				  bool drawLocationComments,
				  const std::string classAlias,
				  std::stringstream & outMessages) const;
	//
	// Emit goto-target comments as PlantUML notes within the sequence diagram.
	//
	void			addGotoComments(const std::vector<std::shared_ptr<UML::CommonStructure::Comment>> & comments,
				  const std::string classAlias,
				  std::stringstream & outMessages) const;

	const UMLExportContext &	m_context;
	LetterSpec			m_spec;
	std::unordered_map<const UML::StructuredClassifiers::Class *, std::string>	m_qualifiedNamesByClass;
	std::unordered_map<const UML::StructuredClassifiers::Class *, std::string>	m_aliasesByClass;
	std::unordered_map<std::string, std::shared_ptr<const UML::StructuredClassifiers::Class>> m_classesByQualifiedName;
};

#endif // PLANTUMLSEQUENCELETTER_H
