#pragma once

#include <CLI/CLI.hpp>

#include <string>
#include <optional>
#include <iostream>
#include <map>

class cmdargs
{
public:
  // argument-consuming parser
  void
  parse(int *argc, char ***argv)
  {
    try
    {
      app.allow_extras();
      app.parse(*argc, *argv);
    }
    catch (const CLI::ParseError &e)
    {
      int tmp = app.exit(e);
      parse_rval = tmp == 0 ? -1 : tmp;
    }

    if (app.remaining().size() > 0)
    {
      std::cout << "Unknown arguments: " << app.remaining().size() << '\n';
      for (auto &a : app.remaining())
      {
        std::cout << a << '\n';
      }
      std::cout << '\n';
      // our new argument count is the remaining arguments plus the program name
      new_argc = app.remaining().size() + 1;
      *argc = new_argc;

      if (new_argv != nullptr)
      {
        // we don't delete i = 0 because it's the program name and we did not actually
        // allocate that!
        for (int i = 1; i < new_argc; ++i)
        {
          delete[] new_argv[i];
        }
        delete[] new_argv;
      }

      new_argv = new char *[new_argc];
      new_argv[0] = (*argv)[0];
      for (int i = 1; i < new_argc; ++i)
      {
        const int strl = app.remaining()[i - 1].size() + 1;
        new_argv[i] = new char[strl];
        snprintf(new_argv[i], strl, "%s", app.remaining()[i - 1].c_str());
      }
      *argv = new_argv;
    }
    else
    {
      *argc = 1;
    }
  }

  cmdargs() = delete;
  cmdargs(const cmdargs &) = delete;
  cmdargs(cmdargs &&) = delete;

  void
  operator=(const cmdargs &)
    = delete;

  ~cmdargs()
  {
    if (new_argv != nullptr)
    {
      // we don't delete i = 0 because it's the program name and we did not actually
      // allocate that!
      for (int i = 1; i < new_argc; ++i)
      {
        delete[] new_argv[i];
      }
      delete[] new_argv;
    }
  }

  cmdargs(int *argc, char ***argv, const std::string name) : app(name)
  {
    app.add_option("-s,--size", size, "vector size (default 512)");
    app.add_option("-i,--iter", max_iter, "maximum number of iterations (default 1000)");

    parse(argc, argv);
  }

  int parse_rval {0};
  size_t size{512};
  size_t max_iter{1000};

private:
  CLI::App app;
  std::vector<char *> remaining_args;
  char **new_argv {nullptr};
  int new_argc {0};
};
