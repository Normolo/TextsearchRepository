package textsearch.client.command;

import textsearch.client.error.InvalidInputException;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Optional;
import java.util.OptionalInt;
import java.util.Set;

/**
 * The words after a command's name, split into plain values, options with a
 * value (--max 5) and flags (--segments). Immutable. A lone "--" ends the
 * options, so values may start with dashes after it.
 */
public record Arguments(List<String> values, Map<String, String> options, Set<String> flags) {
    private static final long MAX_DOCUMENT_ID = 0xFFFF_FFFFL; // uint32 in the .proto

    public Arguments {
        values = List.copyOf(values);
        options = Map.copyOf(options);
        flags = Set.copyOf(flags);
    }

    static Arguments parse(List<String> words, Set<String> knownOptions, Set<String> knownFlags) {
        List<String> values = new ArrayList<>();
        Map<String, String> options = new HashMap<>();
        Set<String> flags = new HashSet<>();
        for (int i = 0; i < words.size(); i++) {
            String word = words.get(i);
            if (word.equals("--")) {
                values.addAll(words.subList(i + 1, words.size()));
                break;
            } else if (knownFlags.contains(word)) {
                flags.add(word);
            } else if (knownOptions.contains(word)) {
                if (i + 1 == words.size()) {
                    throw new InvalidInputException("option " + word + " needs a value");
                }
                if (options.put(word, words.get(++i)) != null) {
                    throw new InvalidInputException("option " + word + " was given twice");
                }
            } else if (word.startsWith("--")) {
                throw new InvalidInputException("unknown option " + word);
            } else {
                values.add(word);
            }
        }
        return new Arguments(values, options, flags);
    }

    Optional<String> option(String name) {
        return Optional.ofNullable(options.get(name));
    }

    /** The value of an option that must be a positive whole number. */
    OptionalInt positiveOption(String name) {
        String value = options.get(name);
        if (value == null) {
            return OptionalInt.empty();
        }
        return OptionalInt.of((int) positive(value, name, Integer.MAX_VALUE));
    }

    /** The document identifier of a command that takes nothing else. */
    long onlyDocumentId() {
        if (values.size() != 1) {
            throw new InvalidInputException("expected exactly one document id");
        }
        return positive(values.getFirst(), "document id", MAX_DOCUMENT_ID);
    }

    private static long positive(String text, String what, long max) {
        try {
            long number = Long.parseLong(text);
            if (number >= 1 && number <= max) {
                return number;
            }
        } catch (NumberFormatException e) {
            // Reported below, together with numbers that are out of range.
        }
        throw new InvalidInputException(what + " must be a whole number from 1 to " + max
                + ", got '" + text + "'");
    }
}
