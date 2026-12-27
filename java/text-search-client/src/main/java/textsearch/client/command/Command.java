package textsearch.client.command;

/** One user request, already checked and ready to run. */
public abstract class Command {
    public abstract void execute(CommandContext context);
}
