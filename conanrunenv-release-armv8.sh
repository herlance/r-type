script_folder="/Users/gottinsogbossi/G-CPP-500-COT-5-1-rtype-4"
echo "echo Restoring environment" > "$script_folder/deactivate_conanrunenv-release-armv8.sh"
for v in LD_LIBRARY_PATH DYLD_LIBRARY_PATH
do
    is_defined="true"
    value=$(printenv $v) || is_defined="" || true
    if [ -n "$value" ] || [ -n "$is_defined" ]
    then
        echo export "$v='$value'" >> "$script_folder/deactivate_conanrunenv-release-armv8.sh"
    else
        echo unset $v >> "$script_folder/deactivate_conanrunenv-release-armv8.sh"
    fi
done


export LD_LIBRARY_PATH="/Users/gottinsogbossi/.conan2/p/b/sfml9c88d046f4638/p/lib:$LD_LIBRARY_PATH"
export DYLD_LIBRARY_PATH="/Users/gottinsogbossi/.conan2/p/b/sfml9c88d046f4638/p/lib:$DYLD_LIBRARY_PATH"